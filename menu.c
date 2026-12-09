#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#define CWD(p,n) _getcwd(p,n)
#define SEP "\\"
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#define MKDIR(p) mkdir(p, 0777)
#define CWD(p,n) getcwd(p,n)
#define SEP "/"
#endif

#define CAP 4096
#define WIDTH 68
static char base[CAP], exe[CAP], ultima[CAP];
static const char *arquivos[] = {"execucao.txt", "tokens.txt", "arvore.txt", "simbolos.txt", "erros_semanticos.txt"};
typedef struct { const char *nome; int codigo, lex, sint, sem; } Caso;
static const Caso casos[] = {
    {"exemplo.alg",0,0,0,0}, {"controle.alg",0,0,0,0},
    {"tipos.alg",0,0,0,0}, {"erro_semantico.alg",1,0,0,7},
    {"erro_sintatico.alg",1,0,2,-1}, {"erros.alg",1,6,4,-1}
};
typedef struct { int codigo, lex, sint, sem, completo; } Resultado;

static int juntar(char *dest, const char *a, const char *b) {
    int n = snprintf(dest, CAP, "%s%s%s", a, SEP, b);
    return n >= 0 && n < CAP;
}
static int existe(const char *p) {
    FILE *f = fopen(p,"rb");
    if (!f) return 0;
    fclose(f); return 1;
}
static void borda(void) {
    int i; putchar('+'); for(i=0;i<WIDTH;i++) putchar('-'); puts("+");
}
static void linha(const char *s) { printf("| %-*.*s |\n", WIDTH-2, WIDTH-2, s); }
static void titulo(const char *s) {
    borda(); linha("ALG26  /  MINI COMPILADOR"); linha(s); borda();
}
static int ler(char *s, size_t n) {
    size_t k; int c;
    if (!fgets(s, (int)n, stdin)) return 0;
    k = strlen(s);
    if (k && s[k-1]=='\n') s[--k]=0;
    else if (!feof(stdin)) { while((c=getchar())!='\n' && c!=EOF) {} puts("Entrada muito longa."); return -1; }
    if (k && s[k-1]=='\r') s[k-1]=0;
    return 1;
}
static void pausa(void) { char s[8]; printf("\nPressione ENTER para voltar..."); fflush(stdout); ler(s,sizeof s); }
static void mostrar(const char *p) {
    char buf[1024]; FILE *f=fopen(p,"r");
    if(!f) { printf("Arquivo indisponivel: %s\n",p); return; }
    while(fgets(buf,sizeof buf,f)) fputs(buf,stdout);
    fclose(f); putchar('\n');
}
static int absoluto(const char *p, char *out) {
#ifdef _WIN32
    DWORD n=GetFullPathNameA(p,CAP,out,NULL); return n && n<CAP;
#else
    if(p[0]=='/') { if(strlen(p)>=CAP) return 0; strcpy(out,p); return 1; }
    return juntar(out,base,p);
#endif
}
/* Cada analise roda em um processo novo e em uma pasta exclusiva. */
static int executar(const char *fonte, const char *pasta, const char *log) {
#ifdef _WIN32
    SECURITY_ATTRIBUTES sa; STARTUPINFOA si; PROCESS_INFORMATION pi;
    HANDLE h, entrada; DWORD codigo; char cmd[CAP*2+8]; int n;
    memset(&sa,0,sizeof sa); sa.nLength=sizeof sa; sa.bInheritHandle=TRUE;
    h=CreateFileA(log,GENERIC_WRITE,FILE_SHARE_READ,&sa,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE) return -1;
    entrada=CreateFileA("NUL",GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(entrada==INVALID_HANDLE_VALUE) { CloseHandle(h); return -1; }
    memset(&si,0,sizeof si); si.cb=sizeof si; si.dwFlags=STARTF_USESTDHANDLES;
    si.hStdOutput=h; si.hStdError=h; si.hStdInput=entrada;
    n=snprintf(cmd,sizeof cmd,"\"%s\" \"%s\"",exe,fonte);
    if(n<0 || n>=(int)sizeof cmd || !CreateProcessA(exe,cmd,NULL,NULL,TRUE,0,NULL,pasta,&si,&pi)) {
        CloseHandle(h); CloseHandle(entrada); return -1;
    }
    CloseHandle(h); CloseHandle(entrada); CloseHandle(pi.hThread);
    if(WaitForSingleObject(pi.hProcess,INFINITE)!=WAIT_OBJECT_0 || !GetExitCodeProcess(pi.hProcess,&codigo)) codigo=99;
    CloseHandle(pi.hProcess); return codigo<=2 ? (int)codigo : -1;
#else
    pid_t pid=fork(); int st;
    if(pid<0) return -1;
    if(pid==0) {
        int fd=open(log,O_WRONLY|O_CREAT|O_TRUNC,0666);
        if(fd<0 || chdir(pasta)<0 || dup2(fd,1)<0 || dup2(fd,2)<0) _exit(99);
        if(fd>2) close(fd);
        execl(exe,exe,fonte,(char*)NULL); _exit(99);
    }
    while(waitpid(pid,&st,0)<0) { if(errno!=EINTR) return -1; }
    return WIFEXITED(st) && WEXITSTATUS(st)<=2 ? WEXITSTATUS(st) : -1;
#endif
}
static int nova_pasta(char *out) {
    char raiz[CAP], nome[80], stamp[40]; time_t agora=time(NULL); int i;
    if(!juntar(raiz,base,"resultados")) return 0;
    if(MKDIR(raiz)!=0 && errno!=EEXIST) return 0;
    if(!strftime(stamp,sizeof stamp,"%Y%m%d_%H%M%S",localtime(&agora))) return 0;
    for(i=0;i<1000;i++) {
        snprintf(nome,sizeof nome,"%s_%03d",stamp,i);
        if(!juntar(out,raiz,nome)) return 0;
        if(MKDIR(out)==0) return 1;
        if(errno!=EEXIST) return 0;
    }
    return 0;
}
static Resultado analisar(const char *fonte,const char *pasta) {
    Resultado r={-1,-2,-2,-2,0}; char log[CAP], p[CAP], s[1024]; FILE *f; int i;
    if(!juntar(log,pasta,arquivos[0])) return r;
    r.codigo=executar(fonte,pasta,log);
    f=fopen(log,"r"); if(!f) return r;
    while(fgets(s,sizeof s,f)) {
        if(sscanf(s,"Erros lexicos: %d | Erros sintaticos: %d",&r.lex,&r.sint)==2) continue;
        if(sscanf(s,"Erros semanticos: %d",&r.sem)==1) continue;
        if(strstr(s,"Analise semantica nao executada.")) r.sem=-1;
    }
    fclose(f);
    r.completo=(r.codigo==0 || r.codigo==1) && r.lex>=0 && r.sint>=0 && r.sem>=-1;
    for(i=1;i<5;i++) if(!juntar(p,pasta,arquivos[i]) || !existe(p)) r.completo=0;
    return r;
}
static const char *sem_texto(int n,char *s) {
    if(n==-1) return "N/E";
    if(n<0) return "?";
    sprintf(s,"%d",n); return s;
}
static void testes(void) {
    char lote[CAP], pasta[CAP], fonte[CAP], p[CAP], sem[32]; FILE *rel; size_t i; int ok=0;
    if(!nova_pasta(lote) || !juntar(p,lote,"resumo.txt") || !(rel=fopen(p,"w"))) { puts("Falha ao criar pasta de resultados."); return; }
    titulo("BATERIA DE TESTES / 6 casos");
    printf("%-22s %5s %5s %5s   %s\n","ARQUIVO","LEX","SINT","SEM","TESTE");
    fprintf(rel,"ARQUIVO\tRETORNO\tLEX\tSINT\tSEM\tTESTE\n");
    for(i=0;i<sizeof casos/sizeof casos[0];i++) {
        const Caso *c=&casos[i]; Resultado r={-1,-2,-2,-2,0}; int passou;
        if(juntar(fonte,base,c->nome) && juntar(pasta,lote,c->nome) && MKDIR(pasta)==0) r=analisar(fonte,pasta);
        passou=r.completo && r.codigo==c->codigo && r.lex==c->lex && r.sint==c->sint && r.sem==c->sem;
        ok+=passou;
        printf("%-22s %5d %5d %5s   [%s]\n",c->nome,r.lex,r.sint,sem_texto(r.sem,sem),passou?"OK":"FALHA");
        fprintf(rel,"%s\t%d\t%d\t%d\t%s\t%s\n",c->nome,r.codigo,r.lex,r.sint,sem_texto(r.sem,sem),passou?"OK":"FALHA");
        if(!passou) fprintf(rel,"Esperado: retorno=%d, lexico=%d, sintatico=%d, semantico=%d\n",c->codigo,c->lex,c->sint,c->sem);
    }
    borda(); printf("%d/6 testes aprovados. N/E = nao executada.\n",ok);
    fprintf(rel,"\n%d/6 testes aprovados. N/E = nao executada.\n",ok); fclose(rel);
    printf("Resultados: %s\n",lote); strcpy(ultima,lote);
}
static void individual(void) {
    char entrada[CAP], fonte[CAP], pasta[CAP], p[CAP]; Resultado r; size_t n;
    titulo("ANALISAR ARQUIVO");
    printf("Caminho do arquivo .alg (ou ENTER para cancelar):\n> "); fflush(stdout);
    if(ler(entrada,sizeof entrada)!=1 || !entrada[0]) return;
    n=strlen(entrada); if(n>=2 && entrada[0]=='\"' && entrada[n-1]=='\"') { entrada[n-1]=0; memmove(entrada,entrada+1,n-1); }
    if(strchr(entrada,'\"') || !absoluto(entrada,fonte) || !existe(fonte)) { puts("Arquivo nao encontrado ou caminho invalido."); return; }
    if(!nova_pasta(pasta)) { puts("Falha ao criar pasta de resultados."); return; }
    r=analisar(fonte,pasta); strcpy(ultima,pasta);
    if(juntar(p,pasta,arquivos[0])) mostrar(p);
    printf("Status: %s\n",!r.completo?"FALHA DE EXECUCAO":r.codigo==0?"ACEITO":"REJEITADO");
    printf("Resultados: %s\n",pasta);
}
static void consultar(void) {
    char pasta[CAP], p[CAP], escolha[32]; int i;
    if(!ultima[0]) { puts("Nenhuma analise nesta sessao."); return; }
    strcpy(pasta,ultima);
    if(juntar(p,ultima,"resumo.txt") && existe(p)) {
        mostrar(p); puts("Escolha o caso para consultar:");
        for(i=0;i<6;i++) printf("%d - %s\n",i+1,casos[i].nome);
        printf("0 - Voltar\n> "); fflush(stdout);
        if(ler(escolha,sizeof escolha)!=1 || strlen(escolha)!=1 || escolha[0]<'1' || escolha[0]>'6') return;
        if(!juntar(pasta,ultima,casos[escolha[0]-'1'].nome)) return;
    }
    for(;;) {
        titulo("CONSULTAR RESULTADOS");
        for(i=0;i<5;i++) printf("%d - %s\n",i+1,arquivos[i]);
        printf("0 - Voltar\n> "); fflush(stdout);
        if(ler(escolha,sizeof escolha)==0 || !strcmp(escolha,"0")) return;
        if(strlen(escolha)==1 && escolha[0]>='1' && escolha[0]<='5' && juntar(p,pasta,arquivos[escolha[0]-'1'])) { mostrar(p); pausa(); }
        else puts("Opcao invalida.");
    }
}
/* Nomes com acentos sem depender da codificacao do arquivo-fonte. */
static void linha_utf8(const char *s) {
    const unsigned char *p = (const unsigned char *)s;
    int largura = 0;
    for (; *p; ++p) if ((*p & 0xC0) != 0x80) ++largura;
    printf("| %s%*s |\n", s, WIDTH - 2 - largura, "");
}
static void sobre(void) {
#ifdef _WIN32
    UINT cp = GetConsoleOutputCP();
    fflush(stdout);
    SetConsoleOutputCP(CP_UTF8);
#endif
    titulo("SOBRE / CTCO06 - COMPILADORES");
    linha("Avaliacao pratica - Projeto front-end para mini compilador");
    linha("");
    linha("O Alg26 reconhece programas de uma linguagem hipotetica.");
    linha("O projeto integra analise lexica (Flex), analise sintatica");
    linha("LALR(1) (Bison), arvore sintatica (AST), tabela de simbolos");
    linha("e analise semantica em C, com tratamento de erros.");
    linha("O menu permite analisar arquivos e automatizar testes.");
    borda();
    linha("AUTORAS");
    linha("Anna Beatryz Costa - 2025007883");
    linha_utf8("Emilly Vit\xC3\xB3ria Pereira da Silva - 2023008676");
    borda();
#ifdef _WIN32
    fflush(stdout);
    if (cp) SetConsoleOutputCP(cp);
#endif
}
int main(void) {
    char escolha[32], p[CAP]; int l;
#ifdef _WIN32
    char *fim; DWORD n=GetModuleFileNameA(NULL,base,CAP);
    if(!n || n>=CAP || !(fim=strrchr(base,'\\'))) return 2;
    *fim=0; if(!SetCurrentDirectoryA(base)) return 2;
    if(!juntar(exe,base,"alg26.exe")) return 2;
    SetConsoleTitleA("Alg26 - Front-end | Compiladores");
#else
    if(!CWD(base,sizeof base) || !juntar(exe,base,"alg26")) return 2;
#endif
    if(!existe(exe)) { puts("Compilador nao encontrado. Execute compilar.bat primeiro."); pausa(); return 2; }
    for(;;) {
        titulo("MENU PRINCIPAL / CTCO06 - COMPILADORES");
        linha("1 - Analisar um programa Alg26");
        linha("2 - Executar todos os testes automatizados");
        linha("3 - Consultar resultados da ultima execucao");
        linha("4 - Consultar estados LALR(1) (parser.output)");
        linha("5 - Sobre o projeto");
        linha("0 - Sair"); borda();
        printf("> "); fflush(stdout); l=ler(escolha,sizeof escolha);
        if(l==0 || !strcmp(escolha,"0")) break;
        if(l<0) continue;
        if(!strcmp(escolha,"1")) individual();
        else if(!strcmp(escolha,"2")) testes();
        else if(!strcmp(escolha,"3")) { consultar(); continue; }
        else if(!strcmp(escolha,"4")) { if(juntar(p,base,"parser.output")) mostrar(p); }
        else if(!strcmp(escolha,"5")) sobre();
        else { puts("Opcao invalida."); continue; }
        pausa();
    }
    return 0;
}
