#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

// FROTA
viatura_t cadastrar_viatura(controle_viaturas_t *controle);
void inicializar_viatura(controle_viaturas_t *controle);
no_viatura_t *cadastrar_no_viatura(viatura_t viatura);
void inserir_no_viatura(controle_viaturas_t *controle, no_viatura_t *no);
void excluir_viatura(controle_viaturas_t *frota, controle_ocorrencias_t *ocorrencias, no_viatura_t *no);

// OCORRENCIA
ocorrencia_t cadastrar_ocorrencia(controle_ocorrencias_t *controle);
void inicializar_ocorrencia(controle_ocorrencias_t *controle);
no_ocorrencia_t *cadastrar_no_ocorrencia(ocorrencia_t ocorrencia);
void inserir_no_ocorrencia(controle_ocorrencias_t *controle, no_ocorrencia_t *no);
void excluir_ocorrencia(controle_ocorrencias_t *controle, no_ocorrencia_t *no);

#endif