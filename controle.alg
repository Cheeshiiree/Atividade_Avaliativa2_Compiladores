PROGRAMA {controle}
INTEIRO arg, fat.
LISTAINT vetor[10].
LEIA arg.
fat := 1.
SE arg MA 0 ENTAO
    FACA
        fat := fat * arg.
        arg := arg - 1.
    ENQUANTO arg MA 1
SENAO
    fat := 0.
FIMSE
vetor[2] := fat.
SE NAO (arg ME 0) EE (fat MA 0 OU arg IG 0) ENTAO
    ESCREVA "fatorial = ", vetor[2].
FIMSE
FIMPROG
