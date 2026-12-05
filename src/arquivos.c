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

// HTML
void exportar_dados_viaturas_html(no_viatura_t *lista) {
    FILE *fp = NULL;

    fp = fopen(FROTAS_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Codigo</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Fabricante</th>");
    fprintf(fp, "<th>Modelo</th>");
    fprintf(fp, "<th>Ano</th>");
    fprintf(fp, "<th>Valor</th>");
    fprintf(fp, "<th>Situacao</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {
        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%i</td>", lista -> viatura.codigo);
        fprintf(fp, "<td>%c</td>", lista -> viatura.tipo);
        fprintf(fp, "<td>%s</td>", lista -> viatura.fabricante);
        fprintf(fp, "<td>%s</td>", lista -> viatura.modelo);
        fprintf(fp, "<td>%i</td>", lista -> viatura.ano);
        fprintf(fp, "<td>%.2f</td>", lista -> viatura.valor);

        if (lista -> viatura.situacao == 1) fprintf(fp, "<td>Ativa</td>");
        else fprintf(fp, "<td>Baixada</td>");

        fprintf(fp, "</tr>\n");

        lista = lista -> prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}

void exportar_dados_ocorrencias_html(no_ocorrencia_t *lista) {
    FILE *fp = NULL;

    fp = fopen(OCORRENCIAS_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Codigo</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Data</th>");
    fprintf(fp, "<th>Nome</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "<th>Viatura</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {
        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%i</td>", lista -> ocorrencia.codigo);
        fprintf(fp, "<td>%i</td>", lista -> ocorrencia.tipo);
        fprintf(fp, "<td>%d/%d/%d</td>", lista -> ocorrencia.data.dia, lista -> ocorrencia.data.mes, lista -> ocorrencia.data.ano);
        fprintf(fp, "<td>%s</td>", lista -> ocorrencia.nome);

        if (lista -> ocorrencia.status == 0) fprintf(fp, "<td>Atendida</td>");
        else fprintf(fp, "<td>Pendente</td>");

        fprintf(fp, "<td>%i</td>", lista -> ocorrencia.viatura);

        fprintf(fp, "</tr>\n");

        lista = lista -> prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}