#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"

// FROTA
void dados_frota(struct viatura v);
void cadastrados_frota(void);
void ativas_frota(void);
void baixa_frota(void);

// OCORRENCIA
void dados_ocorrencia(struct ocorrencia o);
void cadastrados_ocorrencia(void);
void atendidas_ocorrencia(void);
void pendentes_ocorrencia(void);

// ATENDIMENTO
void listar_ocorrencia_viatura_atendimento(void);
void listar_ocorrencia_tipo_atendimento(void);
void listar_ocorrencia_data_atendimento(void);

#endif