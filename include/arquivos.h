#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "tipos.h"

// FROTA
void salvar_viaturas(no_viatura_t *lista);
void ler_viaturas(controle_viaturas_t *controle);
void liberar_viaturas(controle_viaturas_t *controle);

// OCORRENCIA
void salvar_ocorrencias(no_ocorrencia_t *lista);
void ler_ocorrencias(controle_ocorrencias_t *controle);
void liberar_ocorrencias(controle_ocorrencias_t *controle);

// HTML
void exportar_dados_viaturas_html(no_viatura_t *lista);
void exportar_dados_ocorrencias_html(no_ocorrencia_t *lista);

#endif