#ifndef SIMBOLOS_H
#define SIMBOLOS_H
#include <stdio.h>
typedef enum { T_ERRO, T_INTEIRO, T_REAL, T_LOGICO } Tipo;
typedef struct Simbolo {
    char nome[8];
    Tipo tipo;
    int vetor, linha;
    long dimensao;
    struct Simbolo *prox;
} Simbolo;
typedef struct { Simbolo *inicio, *fim; } Tabela;
const Simbolo *buscar(const Tabela *t, const char *nome);
int inserir(Tabela *t, const char *nome, Tipo tipo, int vetor, long dimensao, int linha);
const char *nome_tipo(Tipo tipo);
void imprimir_simbolos(FILE *f, const Tabela *t);
void liberar_simbolos(Tabela *t);
#endif
