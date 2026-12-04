#include "../include/listas.h"

// FROTA
void inicializar_viatura(controle_viaturas_t *viaturas) {
    viaturas -> primeiro = NULL;
    viaturas -> ultimo = NULL;
}

void cadastrar_viatura() {
    viatura_t viatura;
    int qtdviaturas = 0;

    printf("\n===== INCLUIR NOVA VIATURA =====\n");

    printf("\nCodigo: %i\n", qtdviaturas + 1); 
    viatura.codigo = qtdviaturas + 1;
    // + 1 pois a posicao inicial eh 0 porem o codigo inicial eh 1 entao ele ira gerar, comecando em 1, um codigo unico por viatura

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

    viatura.situacao = 1;

    qtdviaturas++;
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
void inicializar_ocorrencia(controle_ocorrencias_t *ocorrencias) {
    ocorrencias -> primeiro = NULL;
    ocorrencias -> ultimo = NULL;
}

void cadastrar_ocorrencia() {
    ocorrencia_t ocorrencia;
    int qtdocorrencias = 0;

    printf("\n===== INCLUIR NOVA OCORRENCIA =====\n");

    printf("\nCodigo: %i\n", qtdocorrencias + 1);
    ocorrencia.codigo = qtdocorrencias + 1;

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

    qtdocorrencias++;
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