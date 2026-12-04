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

    if (controle -> ultimo == NULL) controle -> ultimo -> viatura.codigo = 1;
    else {controle -> ultimo -> viatura.codigo + 1;}

    printf("\nCodigo: %i\n", controle -> ultimo + 1);
    // se controle -> ultimo for NULL, é 1 senão, é o código guardado no ultimo + 1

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

// OCORRENCIA
void inicializar_ocorrencia(controle_ocorrencias_t *controle) {
    controle -> primeiro = NULL;
    controle -> ultimo = NULL;
}

ocorrencia_t cadastrar_ocorrencia(controle_ocorrencias_t *controle) {
    ocorrencia_t ocorrencia;

    printf("\n===== INCLUIR NOVA OCORRENCIA =====\n");

    if (controle -> ultimo == NULL) controle -> ultimo -> ocorrencia.codigo = 1;
    else {controle -> ultimo -> ocorrencia.codigo + 1;}

    printf("\nCodigo: %i\n", controle -> ultimo + 1);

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