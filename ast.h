#ifndef AST_H
#define AST_H
#include <stdio.h>
/* Primeiro filho / proximo irmao. Cada no possui seus filhos. */
typedef struct No {
    const char *tipo;
    char *lexema;
    int linha;
    struct No *filho, *irmao;
} No;
No *novo(const char *tipo, const char *lexema, int linha);
No *anexar(No *pai, No *filho);
No *binario(const char *tipo, int linha, No *a, No *b);
void imprimir(FILE *f, const No *n, int nivel);
void liberar(No *n);
#endif
