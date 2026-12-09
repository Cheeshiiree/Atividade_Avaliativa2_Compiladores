%option noyywrap yylineno noinput nounput never-interactive
%x COMENTARIO
%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "parser.tab.h"

/* Registra os tokens e os entrega ao analisador sintatico. */
FILE *saida;
int erros_lexicos = 0;
static int inicio_comentario;
static void token(const char *tipo, const char *lexema) {
    fprintf(saida, "%d\t%s\t%s\n", yylineno, tipo, lexema);
}
static void erro(int linha, const char *motivo, const char *lexema) {
    fprintf(stderr, "Linha %d: %s: %s\n", linha, motivo, lexema);
    fprintf(saida, "%d\tERRO_LEXICO\t%s: %s\n", linha, motivo, lexema);
    ++erros_lexicos;
}
/* Localizacao do token para mensagens e nos da AST. */
#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = yylineno;
%}
LETRA [a-z]
DIGITO [0-9]
ID {LETRA}({LETRA}|{DIGITO}){0,6}
INT {DIGITO}+
REAL {DIGITO}+,{DIGITO}+
PALAVRA [a-zA-Z][a-zA-Z0-9]*
%%
 /* Comentarios: estado exclusivo, inclusive para varias linhas. */
"{"                         { inicio_comentario = yylineno; BEGIN(COMENTARIO); }
<COMENTARIO>"}"             { BEGIN(INITIAL); }
<COMENTARIO>[^}\n]+         ;
<COMENTARIO>\n              ;
<COMENTARIO><<EOF>>         { erro(inicio_comentario, "Comentario nao fechado", "{"); BEGIN(INITIAL); return 0; }
[ \t\r\n]+                 ;
 /* Palavras reservadas antes dos identificadores. */
"PROGRAMA"                  { token("TK_PROGRAMA", yytext); return TK_PROGRAMA; }
"FIMPROG"                   { token("TK_FIMPROG", yytext); return TK_FIMPROG; }
"INTEIRO"                   { token("TK_INTEIRO", yytext); return TK_INTEIRO; }
"REAL"                      { token("TK_REAL", yytext); return TK_REAL; }
"LISTAINT"                  { token("TK_LISTAINT", yytext); return TK_LISTAINT; }
"LISTAREAL"                 { token("TK_LISTAREAL", yytext); return TK_LISTAREAL; }
"LEIA"                      { token("TK_LEIA", yytext); return TK_LEIA; }
"ESCREVA"                   { token("TK_ESCREVA", yytext); return TK_ESCREVA; }
"SE"                        { token("TK_SE", yytext); return TK_SE; }
"ENTAO"                     { token("TK_ENTAO", yytext); return TK_ENTAO; }
"SENAO"                     { token("TK_SENAO", yytext); return TK_SENAO; }
"FIMSE"                     { token("TK_FIMSE", yytext); return TK_FIMSE; }
"FACA"|"FAÇA"               { token("TK_FACA", yytext); return TK_FACA; }
"ENQUANTO"                  { token("TK_ENQUANTO", yytext); return TK_ENQUANTO; }
"MA"                        { token("TK_MA", yytext); return TK_MA; }
"ME"                        { token("TK_ME", yytext); return TK_ME; }
"IG"                        { token("TK_IG", yytext); return TK_IG; }
"OU"                        { token("TK_OU", yytext); return TK_OU; }
"EE"                        { token("TK_EE", yytext); return TK_EE; }
"NAO"                       { token("TK_NAO", yytext); return TK_NAO; }
 /* Flex escolhe o maior casamento; em empate, a primeira regra. */
{REAL}                      { token("TK_NUMREAL", yytext); yylval.no = novo("NUMREAL", yytext, yylineno); return TK_NUMREAL; }
{INT}                       { token("TK_NUMINT", yytext); yylval.no = novo("NUMINT", yytext, yylineno); return TK_NUMINT; }
{ID}                        { token("TK_ID", yytext); yylval.no = novo("ID", yytext, yylineno); return TK_ID; }
{PALAVRA}                   { erro(yylineno, "Identificador ou palavra reservada invalida", yytext); }
 /* Mensagens: limite de 64 bytes no Flex (ASCII = 64 caracteres). */
\"[^\"\r\n]{0,64}\"         { token("TK_MSG", yytext); yylval.no = novo("MSG", yytext, yylineno); return TK_MSG; }
\'[^\'\r\n]{0,64}\'         { token("TK_MSG", yytext); yylval.no = novo("MSG", yytext, yylineno); return TK_MSG; }
\"[^\"\r\n]*\"              { erro(yylineno, "Mensagem maior que 64 bytes", yytext); }
\'[^\'\r\n]*\'              { erro(yylineno, "Mensagem maior que 64 bytes", yytext); }
\"[^\"\r\n]*                { erro(yylineno, "Mensagem nao fechada", yytext); }
\'[^\'\r\n]*                { erro(yylineno, "Mensagem nao fechada", yytext); }
":="                        { token("TK_ATRIB", yytext); return TK_ATRIB; }
"+"                         { token("TK_SOMA", yytext); return TK_SOMA; }
"-"                         { token("TK_SUB", yytext); return TK_SUB; }
"*"                         { token("TK_MULT", yytext); return TK_MULT; }
"/"                         { token("TK_DIV", yytext); return TK_DIV; }
"."                         { token("TK_PONTO", yytext); return TK_PONTO; }
","                         { token("TK_VIRGULA", yytext); return TK_VIRGULA; }
"("                         { token("TK_ABREPAR", yytext); return TK_ABREPAR; }
")"                         { token("TK_FECHAPAR", yytext); return TK_FECHAPAR; }
"["                         { token("TK_ABRECOL", yytext); return TK_ABRECOL; }
"]"                         { token("TK_FECHACOL", yytext); return TK_FECHACOL; }
.                           { erro(yylineno, "Simbolo invalido", yytext); }
%%
