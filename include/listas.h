#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

// FROTA
void cadastrar_viatura();
void inicializar_viatura(controle_viatura_t *viaturas);
no_viatura_t *cadastrar_no_viatura(viatura_t viatura);

// OCORRENCIA
void cadastrar_ocorrencia();
void inicializar_ocorrencia(controle_ocorrencia_t *ocorrencias);
no_ocorrencia_t *cadastrar_no_ocorrencia(ocorrencia_t ocorrencia);

#endif