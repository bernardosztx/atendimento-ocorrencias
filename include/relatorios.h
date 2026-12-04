#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"

// FROTA
void dados_frota(struct viatura v);
void cadastrados_frota();
void ativas_frota();
void baixa_frota();

// OCORRENCIA
void dados_ocorrencia(struct ocorrencia o);
void cadastrados_ocorrencia();
void atendidas_ocorrencia();
void pendentes_ocorrencia();

// ATENDIMENTO
void listar_ocorrencia_viatura_atendimento();
void listar_ocorrencia_tipo_atendimento();
void listar_ocorrencia_data_atendimento();

#endif