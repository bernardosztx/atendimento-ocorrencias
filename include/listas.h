#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

// FROTA
void cadastrar_viatura(controle_viaturas_t *controle);
void inicializar_viatura(controle_viaturas_t *controle);
no_viatura_t *cadastrar_no_viatura(viatura_t viatura);
void inserir_no_viatura(controle_viaturas_t *controle, no_viatura_t *no);

// OCORRENCIA
void cadastrar_ocorrencia();
void inicializar_ocorrencia(controle_ocorrencias_t *controle);
no_ocorrencia_t *cadastrar_no_ocorrencia(ocorrencia_t ocorrencia);
void inserir_no_ocorrencia(controle_ocorrencias_t *controle, no_ocorrencia_t *no);

#endif