#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include "abb.h"
#include "atividade.h"

/* Define um enum com cada comando */
typedef enum {
    CMD_FIM,
    CMD_CRIAR,
    CMD_BUSCAR,
    CMD_LISTAR,
    CMD_ARVORE,
    CMD_RELATORIO,
    CMD_INVALIDO
} Comando;

/* Converte uma string válida em int */
static bool lerIntValido(const char *string, int *destino) {
    if(string == NULL || *string == '\0'){
        return false;
    }

    char *fim;
    errno = 0;
    long val = strtol(string, &fim, 10);

    if(string == fim || *fim != '\0' || errno == ERANGE || val < INT_MIN || val > INT_MAX){
        return false;
    }

    if(val <= 0){
        return false;
    }

    *destino = (int)val;
    return true;
}

/* Tenta identificar qual comando o usuário digitou, se nao achar nenhum, retorna invalido*/
static Comando identificarComando(const char *comando) {
    if(strcmp(comando, "FIM") == 0) return CMD_FIM;
    if(strcmp(comando, "CRIAR") == 0) return CMD_CRIAR;
    if(strcmp(comando, "BUSCAR") == 0) return CMD_BUSCAR;
    if(strcmp(comando, "LISTAR") == 0) return CMD_LISTAR;
    if(strcmp(comando, "ARVORE") == 0) return CMD_ARVORE;
    if(strcmp(comando, "RELATORIO") == 0) return CMD_RELATORIO;
    return CMD_INVALIDO;
}

/* Tenta processar o comando de fim */
static bool processarFim(void) {
    if(strtok(NULL, " ") != NULL){
        printf("ERRO PARAMETROS\n");
        return false;
    }
    printf("FIM\n");
    return true;
}

/* Funcao para processar a criação de uma ABB */
static void processarCriar(ABB *arvore) {
    int codigo;
    int capacidade;
    char *str_codigo = strtok(NULL, " ");
    char *str_capacidade = strtok(NULL, " ");
    char *titulo = strtok(NULL, " ");
    char *extra = strtok(NULL, " ");

    if(!lerIntValido(str_codigo, &codigo) || !lerIntValido(str_capacidade, &capacidade) || titulo == NULL || strlen(titulo) >= 100 || extra != NULL){
        printf("ERRO PARAMETROS\n");
    }else if(buscarAtividade(arvore, codigo) != NULL){
        printf("ERRO ATIVIDADE_EXISTE\n");
    }else{
        Atividade *novaAtividade = criarAtividade(codigo, titulo, capacidade);
        inserirAbb(arvore, novaAtividade);
        printf("OK CRIAR %d\n", codigo);
    }
}

/* Funcao para processar a busca de uma atividade em uma ABB */
static void processarBuscar(ABB *arvore) {
    int codigo;
    char *str_codigo = strtok(NULL, " ");
    char *extra = strtok(NULL, " ");

    if(!lerIntValido(str_codigo, &codigo) || extra != NULL){
        printf("ERRO PARAMETROS\n");
    }else{
        Atividade *atividade = buscarAtividade(arvore, codigo);
        if(atividade == NULL){
            printf("ERRO ATIVIDADE_INEXISTENTE\n");
        }else{
            printf("ATIVIDADE %d %s %d %d %d\n", atividade->codigo, atividade->titulo, atividade->capacidade, atividade->qtdInscritos, atividade->qtdEspera);
        }
    }
}

/* Funcao para processar a listagem de uma ABB */
static void processarListar(ABB *arvore) {
    if(strtok(NULL, " ") != NULL) printf("ERRO PARAMETROS\n");
    else{
        calcularPercurso(arvore, 0); /* 0 = modo LISTAR no abb.h */
    }
}

/* Funcao para imprimir a arvore em uma ABB */
static void processarArvore(ABB *arvore) {
    if(strtok(NULL, " ") != NULL) printf("ERRO PARAMETROS\n");
    else{
        printf("ARVORE %d %d\n", contarNo(arvore), calcularAltura(arvore));
    }
}

/* Funcao para processar o relatorio de uma ABB */
static void processarRelatorio(ABB *arvore) {
    if(strtok(NULL, " ") != NULL) printf("ERRO PARAMETROS\n");
    else{
        calcularPercurso(arvore, 1); /* 1 = modo RELATORIO no abb.h */
    }
}

/* Funcao principal */
int main(void) {
    ABB *arvore = criarAbb();
    char linha[512];
    bool encerrar = false;

    while(!encerrar && fgets(linha, sizeof(linha), stdin) != NULL){
        linha[strcspn(linha, "\r\n")] = '\0';

        char *comando = strtok(linha, " ");

        if(comando == NULL){
            continue;
        }

        switch(identificarComando(comando)){
            case CMD_FIM:
                encerrar = processarFim();
                break;
            case CMD_CRIAR:
                processarCriar(arvore);
                break;
            case CMD_BUSCAR:
                processarBuscar(arvore);
                break;
            case CMD_LISTAR:
                processarListar(arvore);
                break;
            case CMD_ARVORE:
                processarArvore(arvore);
                break;
            case CMD_RELATORIO:
                processarRelatorio(arvore);
                break;
            default:
                printf("ERRO PARAMETROS\n");
                break;
        }
    }

    destruirAbb(arvore);
    return 0;
}