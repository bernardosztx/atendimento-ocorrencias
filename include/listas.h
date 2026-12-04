#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

// FROTA
void cadastrar_frota();
void inicializar_frota(controle_frota_t *frotas);

// OCORRENCIA
void cadastrar_ocorrencia();
void inicializar_ocorrencia(controle_ocorrencia_t *ocorrencias);

//ATENDIMENTO
void atender_ocorrencia_atendimento();
void inicializar_atendimento(controle_atendimento_t *atendimentos);

#endif