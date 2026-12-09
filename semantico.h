#ifndef SEMANTICO_H
#define SEMANTICO_H
#include "ast.h"
#include "simbolos.h"
int analisar_semantica(const No *raiz, Tabela *t, FILE *diagnosticos);
#endif
