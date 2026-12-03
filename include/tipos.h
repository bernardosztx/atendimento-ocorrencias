#ifndef TIPOS_H
#define TIPOS_H

#include <stdio.h>
#include <string.h>

#define TSTR 100 // define o tamanho maximo da string
#define TFRT 75 // define a quantidade maxima de viaturas
#define TOCR 50 // define a quantidade maxima de ocorrencias

typedef char str[TSTR];

struct viatura {
    int codigo;
    char tipo; // Carro = 'C' / Moto = 'M'
    str fabricante;
    str modelo;
    int ano;
    float valor;
    int situacao; // 0 = Baixada / 1 = Ativa
};

struct data {
    // data separada para conseguir comparar dia, mes e ano em ordem na funcao de atendimento de ocorrencias por intervalo de data
    int dia;
    int mes;
    int ano;
};

struct ocorrencia {
    int codigo;
    int tipo; // 0 = assalto, 1 = latrocinio, 2 = roubo, 3 = furto, 4 = acidente de transito, 5 = outro
    struct data data;
    str nome;
    int status; // 0 = Atendida / 1 = Pendente
    int viatura; // 0 = ainda nao atendida / x = codigo da viatura que atendeu
};

#endif