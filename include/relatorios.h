#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"

// FROTA
void dados_frota(viatura_t v, FILE *fp);
void cadastrados_frota(no_viatura_t *lista, FILE *fp);
void ativas_frota(no_viatura_t *lista, FILE *fp);
void cabecalho_csv_frota(FILE *fp);
void csv_frota(viatura_t v, FILE *fp);
void mostrar_viatura(viatura_t v, FILE *fp);

// OCORRENCIA
void dados_ocorrencia(ocorrencia_t o, FILE *fp);
void cadastrados_ocorrencia(no_ocorrencia_t *lista, FILE *fp);
void atendidas_ocorrencia(no_ocorrencia_t *lista, FILE *fp);
void pendentes_ocorrencia(no_ocorrencia_t *lista, FILE *fp);
void cabecalho_csv_ocorrencia(FILE *fp);
void csv_ocorrencia(ocorrencia_t o, FILE *fp);
void mostrar_ocorrencia(ocorrencia_t o, FILE *fp);

// ATENDIMENTO
void listar_ocorrencia_viatura_atendimento(no_ocorrencia_t *lista, FILE *fp);
void listar_ocorrencia_tipo_atendimento(no_ocorrencia_t *lista, FILE *fp);
void listar_ocorrencia_data_atendimento(no_ocorrencia_t *lista, FILE *fp);



#endif