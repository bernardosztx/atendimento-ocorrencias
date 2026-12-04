#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "tipos.h"

// FROTA
no_viatura_t *localizar_frota(no_viatura_t *lista, int codigo);
void localizar_codigo_frota(no_viatura_t *lista, int codigo);
void localizar_modelo_frota(no_viatura_t *lista, str modelo);
void baixa_frota(no_viatura_t *lista, int codigo);

// OCORRENCIA
no_ocorrencia_t *localizar_ocorrencia(no_ocorrencia_t *lista, int codigo);
void localizar_codigo_ocorrencia(no_ocorrencia_t *lista, int codigo);
void localizar_tipo_ocorrencia(no_ocorrencia_t *lista, int tipo);

// ATENDIMENTO
void atender_ocorrencia_atendimento(no_viatura_t *frota, no_ocorrencia_t *ocorrencias);

#endif