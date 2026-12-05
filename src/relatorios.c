#include "../include/relatorios.h"

// FROTA
void dados_frota(viatura_t v, FILE *fp) {
    fprintf(fp, "\n// ===== // ===== // ===== // ===== //\n");
    fprintf(fp, "\nCodigo: %i\n", v.codigo);

    if (v.tipo == 'C') {
        fprintf(fp, "\nTipo: Carro\n");
    }
    else if (v.tipo == 'M') {
        fprintf(fp, "\nTipo: Moto\n");
    }

    fprintf(fp, "\nFabricante: %s\n", v.fabricante);
    fprintf(fp, "\nModelo: %s\n", v.modelo);
    fprintf(fp, "\nAno: %i\n", v.ano);
    fprintf(fp, "\nValor: %.2f\n", v.valor);

    if (v.situacao == 0) {
        fprintf(fp, "\nSituacao: Baixada\n");
        fprintf(fp, "\n// ===== // ===== // ===== // ===== //\n");
    }
    else if (v.situacao == 1) {
        fprintf(fp, "\nSituacao: Ativa\n");
        fprintf(fp, "\n// ===== // ===== // ===== // ===== //\n");
    } 
}

void cadastrados_frota(no_viatura_t *lista, FILE *fp) {
    if (fp != stdout) cabecalho_csv_frota(fp);

    while (lista) {
        mostrar_viatura(lista -> viatura, fp);
        lista = lista -> prox;
    }
}

void ativas_frota(no_viatura_t *lista, FILE *fp) {
    if (fp != stdout) cabecalho_csv_frota(fp);

    while (lista) {
        if (lista -> viatura.situacao == 1) {
            mostrar_viatura(lista -> viatura, fp);
        }
        lista = lista -> prox;
    }
}

// OCORRENCIA
void dados_ocorrencia(ocorrencia_t o, FILE *fp) {
    fprintf(fp, "\n// ===== // ===== // ===== // ===== //\n");
    fprintf(fp, "\nCodigo (Ocorrencia): %i\n", o.codigo);

    if (o.tipo == 0) {
        fprintf(fp, "\nTipo: Assalto\n");
    }
    else if (o.tipo == 1) {
        fprintf(fp, "\nTipo: Latrocinio\n");
    }
    else if (o.tipo == 2) {
        fprintf(fp, "\nTipo: Roubo\n");
    }
    else if (o.tipo == 3) {
        fprintf(fp, "\nTipo: Furto\n");
    }
    else if (o.tipo == 4) {
        fprintf(fp, "\nTipo: Acidente de transito\n");
    }
    else if (o.tipo == 5) {
        fprintf(fp, "\nTipo: Outro\n");
    }

    fprintf(fp, "\nData: %d/%d/%d\n", o.data.dia, o.data.mes, o.data.ano);
    fprintf(fp, "\nNome: %s\n", o.nome);

    if (o.status == 0) {
        fprintf(fp, "\nStatus: Atendida\n");
    }
    else if (o.status == 1) {
        fprintf(fp, "\nStatus: Pendente\n");
    }

    if (o.viatura > 0) {
        fprintf(fp, "\nCodigo (Viatura): %i\n", o.viatura);
        fprintf(fp, "\n// ===== // ===== // ===== // ===== //\n");
    }
    else {
        fprintf(fp, "\nCodigo (Viatura): Aguardando viatura\n");
        fprintf(fp, "\n// ===== // ===== // ===== // ===== //\n");
    }
}

void cadastrados_ocorrencia(no_ocorrencia_t *lista, FILE *fp) {
    if (fp != stdout) cabecalho_csv_ocorrencia(fp);

    while (lista) {
        mostrar_ocorrencia(lista -> ocorrencia, fp);
        lista = lista -> prox;
    }
}

void atendidas_ocorrencia(no_ocorrencia_t *lista, FILE *fp) {
    if (fp != stdout) cabecalho_csv_ocorrencia(fp);

    while (lista) {
        if (lista -> ocorrencia.status == 0) {
            mostrar_ocorrencia(lista -> ocorrencia, fp);
        }
        lista = lista -> prox;
    }
}

void pendentes_ocorrencia(no_ocorrencia_t *lista, FILE *fp) {
    if (fp != stdout) cabecalho_csv_ocorrencia(fp);

    while (lista) {
        if (lista -> ocorrencia.status == 1) {
            mostrar_ocorrencia(lista -> ocorrencia, fp);
        }
        lista = lista -> prox;
    }
}

void cabecalho_csv_frota(FILE *fp) {
    fprintf(fp, "Codigo; Tipo; Fabricante; Modelo; Ano; Valor; Situacao\n");
}

void csv_frota(viatura_t v, FILE *fp) {
    fprintf(fp, "%i;", v.codigo);
    fprintf(fp, "%c;", v.tipo);
    fprintf(fp, "%s;", v.fabricante);
    fprintf(fp, "%s;", v.modelo);
    fprintf(fp, "%i;", v.ano);
    fprintf(fp, "%.2f;", v.valor);

    if (v.situacao == 1) fprintf(fp, "Ativa\n");
    else fprintf(fp, "Baixada\n");
}

void mostrar_viatura(viatura_t v, FILE *fp) {
    if (fp == stdout) dados_frota(v, fp);
    else csv_frota(v, fp);
}

// ATENDIMENTO
void listar_ocorrencia_viatura_atendimento(no_ocorrencia_t *lista, FILE *fp) {
    int viatura;

    printf("\nCodigo (viatura): ");
    scanf("%i", &viatura);

    printf("\n===== OCORRENCIA(S) ENCONTRADA(S) =====\n");

    if (fp != stdout) cabecalho_csv_ocorrencia(fp);

    while (lista) {
        if (viatura == lista -> ocorrencia.viatura) {
            mostrar_ocorrencia(lista -> ocorrencia, fp);
        }
        lista = lista -> prox;
    }
}

void listar_ocorrencia_tipo_atendimento(no_ocorrencia_t *lista, FILE *fp) {
    int tipo;

    printf("\nLocalizar tipo (0 = Assalto, 1 = Latrocinio, 2 = Roubo, 3 = Furto, 4 = Acidente de transito, 5 = Outro): ");
    scanf("%i", &tipo);

    printf("\n===== TIPO ENCONTRADO =====\n");

    if (fp != stdout) cabecalho_csv_ocorrencia(fp);

    while (lista) {
        if (lista -> ocorrencia.status == 0 && tipo == lista -> ocorrencia.tipo) {
            mostrar_ocorrencia(lista -> ocorrencia, fp);
        }
        lista = lista -> prox;
    }
}

void listar_ocorrencia_data_atendimento(no_ocorrencia_t *lista, FILE *fp) {
    data_t inicial;
    data_t final;
    data_t aux;
    
    printf("\nData inicial (dd/mm/aaaa): ");
    scanf("%d/%d/%d", &inicial.dia, &inicial.mes, &inicial.ano);
    getchar();

    printf("\nData final (dd/mm/aaaa): ");
    scanf("%d/%d/%d", &final.dia, &final.mes, &final.ano);
    getchar();

    printf("\n===== OCORRENCIA(S) ENCONTRADA(S) =====\n");

    if (fp != stdout) cabecalho_csv_ocorrencia(fp);

    while (lista) {
        aux = lista -> ocorrencia.data;

        // comecar comparando o ano primeiro, ja que se o ano (da ocorrencia) for maior/menor do que o inicial/final (ano inicial/final digitado pelo usuario) o if nao precisa percorrer todas as verificacoes porque sao "ou". apenas o dia usa sinal de '>=' ou '<=' ja que se o ano e o mes sao iguais, o dia da ocorrencia, tambem entra na verificacao do usuario
        if (lista -> ocorrencia.status == 0 &&
            ((aux.ano > inicial.ano) || 
            (aux.ano == inicial.ano && aux.mes > inicial.mes) || 
            (aux.ano == inicial.ano && aux.mes == inicial.mes && aux.dia >= inicial.dia)) && 
            ((aux.ano < final.ano) || 
            (aux.ano == final.ano && aux.mes < final.mes) ||
            (aux.ano == final.ano && aux.mes == final.mes && aux.dia <= final.dia))) {
            mostrar_ocorrencia(lista -> ocorrencia, fp);
        }
        lista = lista -> prox;
    }
}

void cabecalho_csv_ocorrencia(FILE *fp) {
    fprintf(fp, "Codigo; Tipo; Data; Nome; Status; Viatura\n");
}

void csv_ocorrencia(ocorrencia_t o, FILE *fp) {
    fprintf(fp, "%i;", o.codigo);
    fprintf(fp, "%i;", o.tipo);
    fprintf(fp, "%d/%d/%d;", o.data.dia, o.data.mes, o.data.ano);
    fprintf(fp, "%s;", o.nome);

    if (o.status == 0) fprintf(fp, "Atendida;");
    else fprintf(fp, "Pendente;");

    fprintf(fp, "%i\n", o.viatura);
}

void mostrar_ocorrencia(ocorrencia_t o, FILE *fp) {
    if (fp == stdout) dados_ocorrencia(o, fp);
    else csv_ocorrencia(o, fp);
}