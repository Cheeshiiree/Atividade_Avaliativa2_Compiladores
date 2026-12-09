Alg26 - etapas B e C
No CMD, nesta pasta: compilar.bat
Depois: alg26.exe exemplo.alg
Outros testes: alg26.exe controle.alg / alg26.exe erro_sintatico.alg
Cada execucao sobrescreve tokens.txt e arvore.txt. Copie-os se desejar preservar.
parser.output apresenta os estados e acoes LALR(1); %expect 0 exige zero conflitos shift/reduce (Bison tambem diagnostica reduce/reduce).
AST: primeiro filho/proximo irmao. SE tem condicao, bloco entao e opcionalmente bloco senao; FACA tem bloco e condicao. INDICE tem ID e expressao; VETOR tem ID e dimensao.
Decisoes: identificadores minusculos; FACA/FAÇA; aspas simples e duplas ASCII; mensagens limitadas a 64 bytes; comentarios ignorados inclusive nome; blocos com um ou mais comandos; declaracoes opcionais; OU < EE < NAO < relacao; sem operador de resto por falta de notacao; sem comparacoes encadeadas. Virgula entre digitos sem espaco constitui real.
Erros sintaticos: sincronizacao por ponto; erros lexicos registrados e descartados; qualquer erro invalida a AST final. Em aborto sintatico o arquivo de tokens pode conter somente o prefixo lido.

Etapas D, E e F:
compilar.bat usa WinFlexBison e GCC C99; procura a pasta data do Winget se necessario.
Testes validos: alg26.exe exemplo.alg / controle.alg / tipos.alg
Teste semantico: alg26.exe erro_semantico.alg (7 erros esperados).
Saidas adicionais: simbolos.txt e erros_semanticos.txt. Todas as saidas sao sobrescritas.
A tabela usa lista ligada, escopo global e preserva a primeira declaracao.
Regras adotadas: dimensao positiva representavel em long; indice inteiro; sem uso de vetor inteiro; real aceita inteiro, nao o inverso; divisao retorna real; demais operadores promovem para real se necessario. Dimensao invalida fica registrada como 0 para evitar erros em cascata.
Nao ha avaliacao de expressoes, verificacao de limites em tempo de execucao ou analise de inicializacao. O enunciado nao define essas regras. A AST e mantida para diagnostico quando apenas a semantica falha; somente retorno 0 indica frontend validado.

Menu de demonstracao (Windows):
Execute compilar.bat e depois Alg26_Menu.exe, ou abra iniciar.bat.
O menu e uma interface em C separada do frontend do compilador.
1: analisa um arquivo existente, inclusive caminho com espacos.
2: executa seis casos e compara codigo de retorno, contagens e arquivos.
3: consulta os arquivos da ultima execucao desta sessao.
4: exibe parser.output.
Cada analise ou lote cria resultados/AAAAMMDD_HHMMSS_NNN, sem sobrescrever
resultados anteriores. Um lote tem uma subpasta por caso e resumo.txt.
N/E significa que a analise semantica nao foi executada.
O compilador original continua disponivel por alg26.exe arquivo.alg.
O menu usa ASCII para evitar problemas de codificacao no CMD. Caminhos
sao tratados pela API ANSI do Windows, sujeitos a pagina de codigo local.

5: Sobre o projeto, com resumo e nomes das autoras.
Execute empacotar.bat para compilar e criar Alg26_Distribuicao.zip
com os executaveis, testes, parser.output e LEIA-ME.txt.
O ZIP de distribuicao nao inclui os fontes. Guarde este projeto para entrega.
