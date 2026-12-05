#include "../include/arquivos.h"
#include "../include/conf.h"
#include "../include/listas.h"

// FROTA
void salvar_viaturas(no_viatura_t *lista) {
    FILE *fp = fopen(ARQ_FROTAS, "wb");

    if (!fp) return;

    while (lista) {
        fwrite(&lista -> viatura, sizeof(viatura_t), 1, fp);
        lista = lista -> prox;
    }

    fclose(fp);
}

void ler_viaturas(controle_viaturas_t *controle) {
    viatura_t viatura;
    FILE *fp = fopen(ARQ_FROTAS, "rb");

    if (!fp) return;

    while (!feof(fp)) {
        fread(&viatura, sizeof(viatura_t), 1, fp);

        if (!feof(fp)) inserir_no_viatura(controle, cadastrar_no_viatura(viatura));
    }

    fclose(fp);
}

void liberar_viaturas(controle_viaturas_t *controle) {
    no_viatura_t *atual = controle -> primeiro;
    no_viatura_t *proximo = NULL;

    while (atual) {
        proximo = atual -> prox;
        free(atual);
        atual = proximo;
    }

    controle -> primeiro = NULL;
    controle -> ultimo = NULL;
}

// OCORRENCIA
void salvar_ocorrencias(no_ocorrencia_t *lista) {
    FILE *fp = fopen(ARQ_OCORRENCIAS, "wb");

    if (!fp) return;

    while (lista) { 
        fwrite(&lista -> ocorrencia, sizeof(ocorrencia_t), 1, fp);
        lista = lista -> prox;
    }

    fclose(fp);
}

void ler_ocorrencias(controle_ocorrencias_t *controle) {
    ocorrencia_t ocorrencia;
    FILE *fp = fopen(ARQ_OCORRENCIAS, "rb");

    if (!fp) return;

    while (!feof(fp)) {
        fread(&ocorrencia, sizeof(ocorrencia_t), 1, fp);

        if (!feof(fp)) inserir_no_ocorrencia(controle, cadastrar_no_ocorrencia(ocorrencia));
    }

    fclose(fp);
}

void liberar_ocorrencias(controle_ocorrencias_t *controle) {
    no_ocorrencia_t *atual = controle -> primeiro;
    no_ocorrencia_t *proximo = NULL;

    while (atual) {
        proximo = atual -> prox;
        free(atual);
        atual = proximo;
    }

    controle -> primeiro = NULL;
    controle -> ultimo = NULL;
}