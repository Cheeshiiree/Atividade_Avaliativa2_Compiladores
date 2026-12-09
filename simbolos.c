#include "simbolos.h"
#include <stdlib.h>
#include <string.h>
const Simbolo *buscar(const Tabela *t, const char *nome) {
    const Simbolo *s;
    for (s = t->inicio; s; s = s->prox)
        if (!strcmp(s->nome, nome)) return s;
    return NULL;
}
int inserir(Tabela *t, const char *nome, Tipo tipo, int vetor, long dimensao, int linha) {
    Simbolo *s;
    if (buscar(t, nome)) return 0;
    s = calloc(1, sizeof *s);
    if (!s) { fputs("Sem memoria\n", stderr); exit(2); }
    strcpy(s->nome, nome);
    s->tipo = tipo;
    s->vetor = vetor;
    s->dimensao = dimensao;
    s->linha = linha;
    if (t->fim) t->fim->prox = s;
    else t->inicio = s;
    t->fim = s;
    return 1;
}
const char *nome_tipo(Tipo tipo) {
    switch (tipo) {
        case T_INTEIRO: return "INTEIRO";
        case T_REAL: return "REAL";
        case T_LOGICO: return "LOGICO";
        default: return "ERRO";
    }
}
void imprimir_simbolos(FILE *f, const Tabela *t) {
    const Simbolo *s;
    fputs("IDENTIFICADOR\tTIPO\tCATEGORIA\tDIMENSAO\tLINHA\n", f);
    for (s = t->inicio; s; s = s->prox) {
        fprintf(f, "%s\t%s\t%s\t", s->nome, nome_tipo(s->tipo), s->vetor ? "VETOR" : "ESCALAR");
        if (s->vetor) fprintf(f, "%ld", s->dimensao); else fputs("-", f);
        fprintf(f, "\t%d\n", s->linha);
    }
}
void liberar_simbolos(Tabela *t) {
    Simbolo *s = t->inicio;
    while (s) { Simbolo *prox = s->prox; free(s); s = prox; }
    t->inicio = t->fim = NULL;
}
