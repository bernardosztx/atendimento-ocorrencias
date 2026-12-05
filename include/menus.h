#ifndef MENUS_H
#define MENUS_H

#include "../include/tipos.h"

int menu_principal();

// FROTA
int menu_frota();
void sub_menu_frota(controle_viaturas_t *frota, controle_ocorrencias_t *ocorrencias);

// OCORRENCIA
int menu_ocorrencia();
void sub_menu_ocorrencia(controle_ocorrencias_t *ocorrencias);

// ATENDIMENTO
int menu_atendimento();
void sub_menu_atendimento(controle_viaturas_t *frota, controle_ocorrencias_t *ocorrencias);

#endif