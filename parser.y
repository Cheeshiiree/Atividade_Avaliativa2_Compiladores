%code requires {
#include "ast.h"
}
%{
#include "ast.h"
#include <stdio.h>
int yylex(void);
void yyerror(const char *s);
extern int yylineno;
No *raiz = NULL;
int erros_sintaticos = 0;
%}
%define parse.error verbose
%define parse.lac full
%locations
%expect 0
%union { No *no; }
%token TK_PROGRAMA TK_FIMPROG TK_INTEIRO TK_REAL TK_LISTAINT TK_LISTAREAL
%token TK_LEIA TK_ESCREVA TK_SE TK_ENTAO TK_SENAO TK_FIMSE TK_FACA TK_ENQUANTO
%token TK_MA TK_ME TK_IG TK_OU TK_EE TK_NAO
%token TK_SOMA TK_SUB TK_MULT TK_DIV TK_ATRIB TK_PONTO TK_VIRGULA
%token TK_ABREPAR TK_FECHAPAR TK_ABRECOL TK_FECHACOL
%token <no> TK_ID TK_NUMINT TK_NUMREAL TK_MSG
%type <no> declaracoes declaracao tipo_escalar tipo_lista lista_ids lista_vetores vetor
%type <no> comandos comando atribuicao leitura escrita lista_variaveis lista_saida item_saida variavel
%type <no> selecao repeticao expressao termo fator condicao conjuncao negacao relacao
%destructor { liberar($$); } <no>
%start programa
%%
/* A raiz fica sob responsabilidade de main, nao da pilha do Bison. */
programa: TK_PROGRAMA declaracoes comandos TK_FIMPROG
    { raiz = binario("PROGRAMA", @1.first_line, $2, $3); }
    ;
/* Recursao a esquerda: a lista cresce a cada reducao. */
declaracoes: %empty { $$ = novo("DECLARACOES", NULL, @$.first_line); }
    | declaracoes declaracao { $$ = anexar($1, $2); }
    ;
declaracao: tipo_escalar lista_ids TK_PONTO
    { $$ = binario("DECLARACAO", @1.first_line, $1, $2); }
    | tipo_lista lista_vetores TK_PONTO
    { $$ = binario("DECLARACAO", @1.first_line, $1, $2); }
    | tipo_escalar error TK_PONTO { liberar($1); $$ = novo("ERRO_DECLARACAO", NULL, @1.first_line); yyerrok; }
    | tipo_lista error TK_PONTO { liberar($1); $$ = novo("ERRO_DECLARACAO", NULL, @1.first_line); yyerrok; }
    ;
tipo_escalar: TK_INTEIRO { $$ = novo("INTEIRO", NULL, @1.first_line); }
    | TK_REAL { $$ = novo("REAL", NULL, @1.first_line); } ;
tipo_lista: TK_LISTAINT { $$ = novo("LISTAINT", NULL, @1.first_line); }
    | TK_LISTAREAL { $$ = novo("LISTAREAL", NULL, @1.first_line); } ;
lista_ids: TK_ID { $$ = anexar(novo("IDS", NULL, @1.first_line), $1); }
    | lista_ids TK_VIRGULA TK_ID { $$ = anexar($1, $3); } ;
lista_vetores: vetor { $$ = anexar(novo("VETORES", NULL, @1.first_line), $1); }
    | lista_vetores TK_VIRGULA vetor { $$ = anexar($1, $3); } ;
vetor: TK_ID TK_ABRECOL TK_NUMINT TK_FECHACOL
    { $$ = binario("VETOR", @1.first_line, $1, $3); } ;
comandos: comando { $$ = anexar(novo("COMANDOS", NULL, @1.first_line), $1); }
    | comandos comando { $$ = anexar($1, $2); } ;
comando: atribuicao | leitura | escrita | selecao | repeticao
    /* Modo panico: descarta ate ponto, sem aceitar programa com erros. */
    | error TK_PONTO { $$ = novo("ERRO_COMANDO", NULL, @1.first_line); yyerrok; } ;
atribuicao: variavel TK_ATRIB expressao TK_PONTO
    { $$ = binario("ATRIBUICAO", @2.first_line, $1, $3); } ;
leitura: TK_LEIA lista_variaveis TK_PONTO
    { $$ = anexar(novo("LEIA", NULL, @1.first_line), $2); } ;
escrita: TK_ESCREVA lista_saida TK_PONTO
    { $$ = anexar(novo("ESCREVA", NULL, @1.first_line), $2); } ;
lista_variaveis: variavel { $$ = anexar(novo("VARIAVEIS", NULL, @1.first_line), $1); }
    | lista_variaveis TK_VIRGULA variavel { $$ = anexar($1, $3); } ;
lista_saida: item_saida { $$ = anexar(novo("SAIDA", NULL, @1.first_line), $1); }
    | lista_saida TK_VIRGULA item_saida { $$ = anexar($1, $3); } ;
item_saida: variavel | TK_MSG ;
variavel: TK_ID
    | TK_ID TK_ABRECOL expressao TK_FECHACOL { $$ = binario("INDICE", @1.first_line, $1, $3); } ;
selecao: TK_SE condicao TK_ENTAO comandos TK_FIMSE
    { $$ = binario("SE", @1.first_line, $2, $4); }
    | TK_SE condicao TK_ENTAO comandos TK_SENAO comandos TK_FIMSE
    { $$ = anexar(binario("SE", @1.first_line, $2, $4), $6); } ;
repeticao: TK_FACA comandos TK_ENQUANTO condicao
    { $$ = binario("FACA", @1.first_line, $2, $4); } ;
/* Niveis gramaticais determinam a precedencia, sem calcular valores. */
expressao: expressao TK_SOMA termo { $$ = binario("SOMA", @2.first_line, $1, $3); }
    | expressao TK_SUB termo { $$ = binario("SUB", @2.first_line, $1, $3); }
    | termo ;
termo: termo TK_MULT fator { $$ = binario("MULT", @2.first_line, $1, $3); }
    | termo TK_DIV fator { $$ = binario("DIV", @2.first_line, $1, $3); }
    | fator ;
fator: TK_NUMINT | TK_NUMREAL | variavel
    | TK_ABREPAR expressao TK_FECHAPAR { $$ = $2; } ;
condicao: condicao TK_OU conjuncao { $$ = binario("OU", @2.first_line, $1, $3); }
    | conjuncao ;
conjuncao: conjuncao TK_EE negacao { $$ = binario("EE", @2.first_line, $1, $3); }
    | negacao ;
negacao: TK_NAO negacao { $$ = anexar(novo("NAO", NULL, @1.first_line), $2); }
    | relacao
    | TK_ABREPAR condicao TK_FECHAPAR { $$ = $2; } ;
relacao: expressao TK_MA expressao { $$ = binario("MA", @2.first_line, $1, $3); }
    | expressao TK_ME expressao { $$ = binario("ME", @2.first_line, $1, $3); }
    | expressao TK_IG expressao { $$ = binario("IG", @2.first_line, $1, $3); } ;
%%
void yyerror(const char *s) {
    ++erros_sintaticos;
    fprintf(stderr, "Linha %d: erro sintatico: %s\n", yylloc.first_line, s);
}
