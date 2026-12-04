#ifndef ATIVIDADE_H
#define ATIVIDADE_H
#include "lista.h"


typedef struct Atividade{
    int codigo;
    char titulo[100];
    int capacidade;
    int qtdInscritos;
    int qtdEspera;
    Lista inscritos; 

    /* É necessário implementar a fila de espera */
} Atividade;

Atividade *criarAtividade(const int codigo, const char* titulo, int capacidade);
void destruirAtividade(Atividade *atividade);

#endif