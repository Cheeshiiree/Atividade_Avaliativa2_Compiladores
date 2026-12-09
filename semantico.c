#include "semantico.h"
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdarg.h>
typedef struct { Tabela *t; FILE *saida; int erros; } Contexto;
static int eh(const No *n, const char *tipo) { return n && !strcmp(n->tipo, tipo); }
static void erro(Contexto *c, const No *n, const char *fmt, ...) {
    va_list args;
    FILE *destinos[] = { stderr, c->saida };
    int i;
    ++c->erros;
    for (i = 0; i < 2; ++i) {
        fprintf(destinos[i], "Linha %d: erro semantico: ", n->linha);
        va_start(args, fmt);
        vfprintf(destinos[i], fmt, args);
        va_end(args);
        fputc('\n', destinos[i]);
    }
}
static int numero(Tipo t) { return t == T_INTEIRO || t == T_REAL; }
static Tipo expressao(Contexto *c, const No *n);
static Tipo variavel(Contexto *c, const No *n) {
    int indexado = eh(n, "INDICE");
    const No *id = indexado ? n->filho : n;
    const Simbolo *s = buscar(c->t, id->lexema);
    Tipo indice = indexado ? expressao(c, id->irmao) : T_INTEIRO;
    int valido = 1;
    if (indexado && indice != T_INTEIRO && indice != T_ERRO) {
        erro(c, n, "indice de '%s' deve ser inteiro", id->lexema); valido = 0;
    }
    if (!s) { erro(c, id, "variavel '%s' nao declarada", id->lexema); return T_ERRO; }
    if (indexado != s->vetor) {
        erro(c, n, indexado ? "escalar '%s' nao pode ser indexado" : "vetor '%s' exige indice", id->lexema);
        valido = 0;
    }
    return valido && indice != T_ERRO ? s->tipo : T_ERRO;
}
static Tipo expressao(Contexto *c, const No *n) {
    Tipo a, b;
    if (eh(n, "NUMINT")) return T_INTEIRO;
    if (eh(n, "NUMREAL")) return T_REAL;
    if (eh(n, "ID") || eh(n, "INDICE")) return variavel(c, n);
    a = expressao(c, n->filho);
    if (eh(n, "NAO")) {
        if (a == T_ERRO) return T_ERRO;
        if (a == T_LOGICO) return T_LOGICO;
        erro(c, n, "NAO exige operando logico"); return T_ERRO;
    }
    b = expressao(c, n->filho->irmao);
    /* Propaga tipo de erro para evitar diagnosticos em cascata. */
    if (a == T_ERRO || b == T_ERRO) return T_ERRO;
    if (eh(n, "OU") || eh(n, "EE")) {
        if (a == T_LOGICO && b == T_LOGICO) return T_LOGICO;
        erro(c, n, "operador %s exige operandos logicos", n->tipo); return T_ERRO;
    }
    if (!numero(a) || !numero(b)) {
        erro(c, n, "operador %s exige operandos numericos", n->tipo); return T_ERRO;
    }
    if (eh(n, "MA") || eh(n, "ME") || eh(n, "IG")) return T_LOGICO;
    /* Divisao real; os demais operadores promovem inteiro para real. */
    if (eh(n, "DIV") || a == T_REAL || b == T_REAL) return T_REAL;
    return T_INTEIRO;
}
static void declaracoes(Contexto *c, const No *bloco) {
    const No *d, *item, *id, *tipo;
    for (d = bloco->filho; d; d = d->irmao) {
        int vetor;
        Tipo t;
        tipo = d->filho;
        vetor = eh(tipo, "LISTAINT") || eh(tipo, "LISTAREAL");
        t = eh(tipo, "INTEIRO") || eh(tipo, "LISTAINT") ? T_INTEIRO : T_REAL;
        for (item = tipo->irmao->filho; item; item = item->irmao) {
            long dim = 0;
            id = vetor ? item->filho : item;
            if (vetor) {
                errno = 0;
                dim = strtol(id->irmao->lexema, NULL, 10);
                if (errno == ERANGE || dim <= 0) {
                    erro(c, id, "dimensao invalida de '%s'", id->lexema);
                    dim = 0;
                }
            }
            if (!inserir(c->t, id->lexema, t, vetor, dim, id->linha))
                erro(c, id, "declaracao duplicada de '%s'", id->lexema);
        }
    }
}
static void comandos(Contexto *c, const No *bloco);
static void condicao(Contexto *c, const No *n) {
    Tipo t = expressao(c, n);
    if (t != T_ERRO && t != T_LOGICO) erro(c, n, "condicao deve ser logica");
}
static void comando(Contexto *c, const No *n) {
    const No *p = n->filho;
    Tipo a, b;
    if (eh(n, "ATRIBUICAO")) {
        a = variavel(c, p); b = expressao(c, p->irmao);
        if (a != T_ERRO && b != T_ERRO && a != b && !(a == T_REAL && b == T_INTEIRO))
            erro(c, n, "atribuicao incompativel: %s recebe %s", nome_tipo(a), nome_tipo(b));
    } else if (eh(n, "LEIA") || eh(n, "ESCREVA")) {
        for (p = p->filho; p; p = p->irmao)
            if (!eh(p, "MSG")) variavel(c, p);
    } else if (eh(n, "SE")) {
        condicao(c, p);
        comandos(c, p->irmao);
        if (p->irmao->irmao) comandos(c, p->irmao->irmao);
    } else if (eh(n, "FACA")) {
        comandos(c, p);
        condicao(c, p->irmao);
    }
}
static void comandos(Contexto *c, const No *bloco) {
    const No *n;
    for (n = bloco->filho; n; n = n->irmao) comando(c, n);
}
int analisar_semantica(const No *raiz, Tabela *t, FILE *diagnosticos) {
    Contexto c = { t, diagnosticos, 0 };
    declaracoes(&c, raiz->filho);
    comandos(&c, raiz->filho->irmao);
    return c.erros;
}
