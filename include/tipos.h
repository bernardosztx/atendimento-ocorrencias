#ifndef TIPOS_H
#define TIPOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TSTR 100 // define o tamanho maximo da string

typedef char str[TSTR];

typedef struct viatura {
    int codigo;
    char tipo; // Carro = 'C' / Moto = 'M'
    str fabricante;
    str modelo;
    int ano;
    float valor;
    int situacao; // 0 = Baixada / 1 = Ativa
} viatura_t;

typedef struct ocorrencia {
    int codigo;
    int tipo; // 0 = assalto, 1 = latrocinio, 2 = roubo, 3 = furto, 4 = acidente de transito, 5 = outro
    data_t data;
    str nome;
    int status; // 0 = Atendida / 1 = Pendente
    int viatura; // 0 = ainda nao atendida / x = codigo da viatura que atendeu
} ocorrencia_t;

typedef struct no_viatura {
    viatura_t viatura;
    struct no_viatura *prox;
} no_viatura_t;

typedef struct no_ocorrencia {
    ocorrencia_t ocorrencia;
    struct no_ocorrencia *prox;
} no_ocorrencia_t;

typedef struct no_atendimento {
    viatura_t viatura;
    ocorrencia_t ocorrencia;
    struct no_atendimento *prox;
} no_atendimento_t;


typedef struct controle_viatura {
    no_viatura_t *primeiro;
    no_viatura_t *ultimo;
} controle_viatura_t;

typedef struct controle_ocorrencia {
    no_ocorrencia_t *primeiro;
    no_ocorrencia_t *ultimo;
} controle_ocorrencia_t;

typedef struct controle_atendimento {
    no_atendimento_t *primeiro;
    no_atendimento_t *ultimo;
} controle_atendimento_t;

typedef struct data {
    // data separada para conseguir comparar dia, mes e ano em ordem na funcao de atendimento de ocorrencias por intervalo de data
    int dia;
    int mes;
    int ano;
} data_t;



#endif