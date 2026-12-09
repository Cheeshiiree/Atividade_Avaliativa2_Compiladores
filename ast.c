#include "ast.h"
#include <stdlib.h>
#include <string.h>
/* Copiamos o lexema pois yytext e reutilizado pelo Flex. */
No *novo(const char *tipo, const char *lexema, int linha) {
    No *n = calloc(1, sizeof *n);
    if (!n) { fprintf(stderr, "Sem memoria\n"); exit(2); }
    n->tipo = tipo; n->linha = linha;
    if (lexema) {
        n->lexema = malloc(strlen(lexema)+1);
        if (!n->lexema) exit(2);
        strcpy(n->lexema, lexema);
    }
    return n;
}
/* Preserva a ordem em que os filhos aparecem no programa. */
No *anexar(No *pai, No *filho) {
    No **q = &pai->filho;
    while (*q) q = &(*q)->irmao;
    *q = filho;
    return pai;
}
No *binario(const char *tipo, int linha, No *a, No *b) {
    return anexar(anexar(novo(tipo, NULL, linha), a), b);
}
void imprimir(FILE *f, const No *n, int nivel) {
    int i;
    for (; n; n=n->irmao) {
        for (i=0; i<nivel; ++i) fputs("  ", f);
        fprintf(f, "%s", n->tipo);
        if (n->lexema) fprintf(f, ": %s", n->lexema);
        fprintf(f, " [linha %d]\n", n->linha);
        imprimir(f, n->filho, nivel+1);
    }
}
void liberar(No *n) {
    if (!n) return;
    liberar(n->filho); liberar(n->irmao);
    free(n->lexema); free(n);
}
