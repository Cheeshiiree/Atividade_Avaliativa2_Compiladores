#include <stdio.h>
#include "ast.h"
#include "parser.tab.h"
#include "semantico.h"
extern FILE *yyin, *saida;
extern No *raiz;
extern int erros_lexicos, erros_sintaticos;
int main(int argc, char **argv) {
    FILE *arvore, *simbolos, *diagnosticos;
    Tabela tabela = { NULL, NULL };
    int resultado, semanticos = 0, analisado = 0;
    if (argc != 2) { fprintf(stderr, "Uso: alg26 entrada.alg\n"); return 2; }
    yyin = fopen(argv[1], "r");
    if (!yyin) { perror(argv[1]); return 2; }
    saida = fopen("tokens.txt", "w");
    arvore = fopen("arvore.txt", "w");
    simbolos = fopen("simbolos.txt", "w");
    diagnosticos = fopen("erros_semanticos.txt", "w");
    if (!saida || !arvore || !simbolos || !diagnosticos) {
        perror("Saida");
        if (saida) fclose(saida);
        if (arvore) fclose(arvore);
        if (simbolos) fclose(simbolos);
        if (diagnosticos) fclose(diagnosticos);
        fclose(yyin); return 2;
    }
    fputs("LINHA\tTOKEN\tLEXEMA\n", saida);
    resultado = yyparse();
    if (!resultado && !erros_lexicos && !erros_sintaticos) {
        imprimir(arvore, raiz, 0);
        analisado = 1;
        semanticos = analisar_semantica(raiz, &tabela, diagnosticos);
        imprimir_simbolos(simbolos, &tabela);
        fprintf(diagnosticos, "Total: %d erro(s) semantico(s).\n", semanticos);
        if (!semanticos) puts("Programa reconhecido. AST validada.");
        else puts("Programa rejeitado por erros semanticos. AST apenas sintatica.");
    } else {
        fputs("Programa invalido: AST nao disponibilizada.\n", arvore);
        fputs("Tabela nao disponibilizada.\n", simbolos);
        fputs("Analise semantica nao executada.\n", diagnosticos);
        puts("Programa rejeitado.");
    }
    printf("Erros lexicos: %d | Erros sintaticos: %d\n", erros_lexicos, erros_sintaticos);
    if (analisado) printf("Erros semanticos: %d\n", semanticos);
    else puts("Analise semantica nao executada.");
    liberar_simbolos(&tabela); liberar(raiz);
    fclose(yyin); fclose(saida); fclose(arvore); fclose(simbolos); fclose(diagnosticos);
    return resultado || erros_lexicos || erros_sintaticos || semanticos ? 1 : 0;
}
