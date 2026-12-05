#include "../include/listas.h"
#include "../include/utils.h"
#include <ctype.h>

// FROTA
void inicializar_viatura(controle_viaturas_t *controle) {
    controle -> primeiro = NULL;
    controle -> ultimo = NULL;
}

viatura_t cadastrar_viatura(controle_viaturas_t *controle) {
    viatura_t viatura;

    printf("\n===== INCLUIR NOVA VIATURA =====\n");

    if (controle -> ultimo == NULL) viatura.codigo = 1;
    else {viatura.codigo = controle -> ultimo -> viatura.codigo + 1;}

    printf("\nCodigo: %i\n", viatura.codigo);
    // se a lista estiver vazia o código é 1, senão é o código do último + 1

    printf("\nTipo (C/M): ");
    scanf("%c", &viatura.tipo);
    viatura.tipo = toupper(viatura.tipo);
    getchar();

    printf("\nFabricante: ");
    fgets(viatura.fabricante, TSTR, stdin);
    viatura.fabricante[strlen(viatura.fabricante) - 1] = '\0';
    maiuscula(viatura.fabricante);

    printf("\nModelo: ");
    fgets(viatura.modelo, TSTR, stdin);
    viatura.modelo[strlen(viatura.modelo) - 1] = '\0';
    maiuscula(viatura.modelo);

    printf("\nAno: ");
    scanf("%i", &viatura.ano);

    printf("\nValor: ");
    scanf("%f", &viatura.valor);
    getchar();

    viatura.situacao = 1;

    return viatura;
}

no_viatura_t *cadastrar_no_viatura(viatura_t viatura) {
    no_viatura_t *no = NULL;

    no = malloc(sizeof(no_viatura_t));

    no -> viatura = viatura;
    no -> prox = NULL;

    return no;
}

void inserir_no_viatura(controle_viaturas_t *controle, no_viatura_t *no) {
    if (!controle -> primeiro && !controle -> ultimo) {
        controle -> primeiro = controle -> ultimo = no;        
    }
    else {
        controle -> ultimo -> prox = no;
        controle -> ultimo = no;
    }
}

void excluir_viatura(controle_viaturas_t *frota, controle_ocorrencias_t *ocorrencias, no_viatura_t *no) {
    no_viatura_t *anterior = NULL;
    no_ocorrencia_t *ocorrencia = NULL;
    no_ocorrencia_t *proximo = NULL;

    if (!no) {
        printf("\n===== CODIGO INEXISTENTE =====\n");
    }

    else {
        ocorrencia = ocorrencias -> primeiro;

        while (ocorrencia) {
            proximo = ocorrencia -> prox;

            if (ocorrencia -> ocorrencia.viatura == no -> viatura.codigo) excluir_ocorrencia(ocorrencias, ocorrencia);
        
            ocorrencia = proximo;
        }

        if (frota -> primeiro == no) {
            frota -> primeiro = no -> prox;

            if (frota -> primeiro == NULL) frota -> ultimo = NULL;
        }

        else {
            for (anterior = frota -> primeiro; anterior -> prox != no; anterior = anterior -> prox);

            anterior -> prox = no -> prox;

            if (frota -> ultimo == no) frota -> ultimo = anterior;
        }

        free(no);

        printf("\n===== VIATURA EXCLUIDA =====\n");
    }
}


// OCORRENCIA
void inicializar_ocorrencia(controle_ocorrencias_t *controle) {
    controle -> primeiro = NULL;
    controle -> ultimo = NULL;
}

ocorrencia_t cadastrar_ocorrencia(controle_ocorrencias_t *controle) {
    ocorrencia_t ocorrencia;

    printf("\n===== INCLUIR NOVA OCORRENCIA =====\n");

    if (controle -> ultimo == NULL) ocorrencia.codigo = 1;
    else {ocorrencia.codigo = controle -> ultimo -> ocorrencia.codigo + 1;}

    printf("\nCodigo: %i\n", ocorrencia.codigo);

    printf("\nTipo (0 = Assalto, 1 = Latrocinio, 2 = Roubo, 3 = Furto, 4 = Acidente de transito, 5 = Outro): ");
    scanf("%i", &ocorrencia.tipo);
    getchar();

    printf("\nData (dd/mm/aaaa): ");
    scanf("%d/%d/%d", &ocorrencia.data.dia, &ocorrencia.data.mes, &ocorrencia.data.ano); // mascara de formatacao '%d' em vez de '%i' para aceitar numeros como 08
    getchar();

    printf("\nSeu nome: ");
    fgets(ocorrencia.nome, TSTR, stdin);
    ocorrencia.nome[strlen(ocorrencia.nome) - 1] = '\0';
    // remocao do '\n' no final da string para nao ficar no final da string e pular uma linha se for imprimido no terminal ou atrapalhar na comparacao de duas string, ja que o '\n' eh um caracter
    maiuscula(ocorrencia.nome);

    ocorrencia.status = 1;

    ocorrencia.viatura = 0;

    return ocorrencia;
}

no_ocorrencia_t *cadastrar_no_ocorrencia(ocorrencia_t ocorrencia) {
    no_ocorrencia_t *no = NULL;

    no = malloc(sizeof(no_ocorrencia_t));

    no -> ocorrencia = ocorrencia;
    no -> prox = NULL;

    return no;    
}

void inserir_no_ocorrencia(controle_ocorrencias_t *controle, no_ocorrencia_t *no) {
    if (!controle -> primeiro && !controle -> ultimo) {
        controle -> primeiro = controle -> ultimo = no;        
    }
    else {
        controle -> ultimo -> prox = no;
        controle -> ultimo = no;
    }
}

void excluir_ocorrencia(controle_ocorrencias_t *controle, no_ocorrencia_t *no) {
    no_ocorrencia_t *anterior = NULL;

    if (!no) {
        printf("\n===== CODIGO INEXISTENTE =====\n");
    }

    else if (no  == controle -> primeiro) {
        controle -> primeiro = no -> prox;

        if (controle -> primeiro == NULL) controle -> ultimo = NULL;

        free(no);

        printf("\n===== OCORRENCIA EXCLUIDA =====\n");

    }

    else {

        for (anterior = controle -> primeiro; anterior -> prox != no; anterior = anterior -> prox);

        anterior -> prox = no -> prox;

        if (controle -> ultimo == no) controle -> ultimo = anterior;

        free(no);

        printf("\n===== OCORRENCIA EXCLUIDA =====\n");
    }
    
}
