#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TSTR 100 // define o tamanho maximo da string
#define TFRT 75 // define a quantidade maxima de viaturas
#define TOCR 50 // define a quantidade maxima de ocorrencias

typedef char str[TSTR];

struct viatura {
    int codigo;
    char tipo; // Carro = 'C' / Moto = 'M'
    str fabricante;
    str modelo;
    int ano;
    float valor;
    int situacao; // 0 = Baixada / 1 = Ativa
};

struct data {
    // data separada para conseguir comparar dia, mes e ano em ordem na funcao de atendimento de ocorrencias por intervalo de data
    int dia;
    int mes;
    int ano;
};

struct ocorrencia {
    int codigo;
    int tipo; // 0 = assalto, 1 = latrocinio, 2 = roubo, 3 = furto, 4 = acidente de transito, 5 = outro
    struct data data;
    str nome;
    int status; // 0 = Atendida / 1 = Pendente
    int viatura; // 0 = ainda nao atendida / x = codigo da viatura que atendeu
};


int menu_principal(void);
void maiuscula(str string); // converter textos para maiuscula para nao dar erro de comparacao, ja que 'a' (97) eh diferente de 'A' (65) de acordo com a tabela ascii

// funcoes frota
int menu_frota(void);
void sub_menu_frota(void);
void cadastrar_frota(void);
void dados_frota(struct viatura v);
void cadastrados_frota(void);
void ativas_frota(void);
void baixa_frota(void);
void localizar_modelo_frota(void);
int localizar_frota(int);
void localizar_codigo_frota(void);

// funcoes ocorrencia
int menu_ocorrencia(void);
void sub_menu_ocorrencia(void);
void cadastrar_ocorrencia(void);
void dados_ocorrencia(struct ocorrencia o);
void cadastrados_ocorrencia(void);
void atendidas_ocorrencia(void);
void pendentes_ocorrencia(void);
int localizar_ocorrencia(int);
void localizar_codigo_ocorrencia(void);
void localizar_tipo_ocorrencia(void);

// funcoes atendimento
int menu_atendimento(void);
void sub_menu_atendimento(void);
void atender_ocorrencia_atendimento(void);
void listar_ocorrencia_viatura_atendimento(void);
void listar_ocorrencia_tipo_atendimento(void);
void listar_ocorrencia_data_atendimento(void);

// vetores globais pois varias funcoes utilizam eles
struct viatura frota[TFRT];
struct ocorrencia ocorrencias[TOCR];

// contadores globais pois varias funcoes utilizam eles alem de guardarem a proxima posicao livre do vetor
int qtdviaturas = 0;
int qtdocorrencias = 0;

int main() {
    int opc_principal;

    do {
        opc_principal = menu_principal();
        
        switch (opc_principal) {
            case 1: 
                sub_menu_frota();
                break;

            case 2:
                sub_menu_ocorrencia();
                break;

            case 3:
                sub_menu_atendimento();
                break;

            case 0:
                printf("\n===== PROGRAMA ENCERRADO =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc_principal != 0);
    

    return 0;
}

int menu_principal(void) {
    int opc;

    printf("\n\n===== MENU PRINCIPAL =====\n\n");
    printf("\n1 - Cadastro de frotas\n");
    printf("\n2 - Cadastro de ocorrencia\n");
    printf("\n3 - Atendimento de ocorrencia\n");
    printf("\n0 - Encerrar o programa\n");
    printf("\nusr::");

    scanf("%i", &opc);
    getchar(); // previne a proxima funcao, que consiga ler char, de armazenar o '\n'

    return opc;
}

int menu_frota(void) {
    int opc;

    printf("\n\n===== CADASTRO DE FROTA =====\n\n");
    printf("\n1 - Incluir nova viatura\n");
    printf("\n2 - Listar todas as viaturas\n");
    printf("\n3 - Listar viaturas ativas\n");
    printf("\n4 - Listar viaturas por modelo\n");
    printf("\n5 - Dar baixa em uma viatura\n");
    printf("\n6 - Consultar viatura por codigo\n");
    printf("\n0 - Voltar\n");
    printf("\nusr::");

    scanf("%i", &opc);
    getchar();

    return opc;
}

void cadastrar_frota(void) {
    struct viatura aux;

    printf("\n===== INCLUIR NOVA VIATURA =====\n");

    printf("\nCodigo: %i\n", qtdviaturas + 1); 
    aux.codigo = qtdviaturas + 1;
    // + 1 pois a posicao inicial eh 0 porem o codigo inicial eh 1 entao ele ira gerar, comecando em 1, um codigo unico por viatura

    printf("\nTipo (C/M): ");
    scanf("%c", &aux.tipo);
    aux.tipo = toupper(aux.tipo);
    getchar();

    printf("\nFabricante: ");
    fgets(aux.fabricante, TSTR, stdin);
    aux.fabricante[strlen(aux.fabricante) - 1] = '\0';
    maiuscula(aux.fabricante);

    printf("\nModelo: ");
    fgets(aux.modelo, TSTR, stdin);
    aux.modelo[strlen(aux.modelo) - 1] = '\0';
    maiuscula(aux.modelo);

    printf("\nAno: ");
    scanf("%i", &aux.ano);

    printf("\nValor: ");
    scanf("%f", &aux.valor);

    aux.situacao = 1;

    frota[qtdviaturas] = aux;
    qtdviaturas++;
}

void dados_frota(struct viatura v) {
    printf("\n// ===== // ===== // ===== // ===== //\n");
    printf("\nCodigo: %i\n", v.codigo);

    if (v.tipo == 'C') {
        printf("\nTipo: Carro\n");
    }
    else if (v.tipo == 'M') {
        printf("\nTipo: Moto\n");
    }

    printf("\nFabricante: %s\n", v.fabricante);
    printf("\nModelo: %s\n", v.modelo);
    printf("\nAno: %i\n", v.ano);
    printf("\nValor: %.2f\n", v.valor);

    if (v.situacao == 0) {
        printf("\nSituacao: Baixada\n");
        printf("\n// ===== // ===== // ===== // ===== //\n");
    }
    else if (v.situacao == 1) {
        printf("\nSituacao: Ativa\n");
        printf("\n// ===== // ===== // ===== // ===== //\n");
    }
}

void cadastrados_frota(void) {
    printf("\n===== VIATURA(S) CADASTRADA(S) =====\n");
    for (int i = 0; i < qtdviaturas; i++) {
        dados_frota(frota[i]);
    }
}

void ativas_frota(void) {
    printf("\n===== VIATURA(S) ATIVA(S) =====\n");
    for (int i = 0; i < qtdviaturas; i++) {
        if (frota[i].situacao == 1) {
            dados_frota(frota[i]);
        }
    }
}

int localizar_frota(int codigo) {
    for (int i = 0; i < qtdviaturas; i++) {
        if (codigo == frota[i].codigo) {
            return i; // retornara a posicao da viatura
        }
    }
    return - 1; // caso nao encontre nada ele retorna um valor invalido, ja que o vetor comeca em 0 ele nao aceita - 1 como posicao valida
}

void maiuscula(str string) {
    for (int i = 0; i < strlen(string); i++) {
        string[i] = toupper(string[i]);
    }
}

void sub_menu_frota(void) {
    int opc;

    do {
        opc = menu_frota();
        switch(opc) {
            case 1:
                cadastrar_frota();
                break;

            case 2:
                cadastrados_frota();
                break;

            case 3:
                ativas_frota();
                break;
            
            case 4:
                localizar_modelo_frota();
                break;

            case 5:
                baixa_frota();
                break;

            case 6:
                localizar_codigo_frota();
                break;
            
            case 0:
                printf("\n===== VOLTAR =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc != 0);
}

void localizar_modelo_frota(void) {
    str mod;

    printf("\nLocalizar modelo: ");
    fgets(mod, TSTR, stdin);
    mod[strlen(mod) - 1] = '\0';

    maiuscula(mod);

    printf("\n===== MODELO(S) ENCONTRADO(S) =====\n");

    for (int i = 0; i < qtdviaturas; i++) {
        if (!strcmp(mod, frota[i].modelo)) {
            dados_frota(frota[i]);
        }
    }
}

void localizar_codigo_frota(void) {
    int cod;
    int pos;

    printf("\nLocalizar codigo: ");
    scanf("%i", &cod);
                
    pos = localizar_frota(cod);

    if (pos >= 0) {
        dados_frota(frota[pos]);
    }
    else {
        printf("\n===== CODIGO INEXISTENTE =====\n");
    }
}

void baixa_frota(void) {
    int cod;
    int pos;

    printf("\nLocalizar codigo: ");
    scanf("%i", &cod);

    pos = localizar_frota(cod);

    if (pos >= 0) {
        frota[pos].situacao = 0;
        printf("\n===== BAIXA EFETUADA =====\n");
    }
    else {
        printf("\n===== CODIGO INEXISTENTE =====\n");
    }
}

void sub_menu_ocorrencia(void) {
    int opc;

    do {
        opc = menu_ocorrencia();
        switch(opc) {
            case 1:
                cadastrar_ocorrencia();
                break;

            case 2:
                cadastrados_ocorrencia();
                break;

            case 3:
                atendidas_ocorrencia();
                break;
            
            case 4:
                pendentes_ocorrencia();
                break;

            case 5:
                localizar_codigo_ocorrencia();
                break;

            case 6:
                localizar_tipo_ocorrencia();
                break;
            
            case 0:
                printf("\n===== VOLTAR =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc != 0);
}

int menu_ocorrencia(void) {
    int opc;

    printf("\n\n===== CADASTRO DE OCORRENCIA =====\n\n");
    printf("\n1 - Incluir nova ocorrencia\n");
    printf("\n2 - Listar todas as ocorrencias\n");
    printf("\n3 - Listar ocorrencias atendidas\n");
    printf("\n4 - Listar ocorrencias pendentes\n");
    printf("\n5 - Consultar ocorrencia por codigo\n");
    printf("\n6 - Consultar ocorrencia por tipo\n");
    printf("\n0 - Voltar\n");
    printf("\nusr::");

    scanf("%i", &opc);
    getchar();

    return opc;
}

void cadastrar_ocorrencia(void) {
    struct ocorrencia aux;

    printf("\n===== INCLUIR NOVA OCORRENCIA =====\n");

    printf("\nCodigo: %i\n", qtdocorrencias + 1);
    aux.codigo = qtdocorrencias + 1;

    printf("\nTipo (0 = Assalto, 1 = Latrocinio, 2 = Roubo, 3 = Furto, 4 = Acidente de transito, 5 = Outro): ");
    scanf("%i", &aux.tipo);
    getchar();

    printf("\nData (dd/mm/aaaa): ");
    scanf("%d/%d/%d", &aux.data.dia, &aux.data.mes, &aux.data.ano); // mascara de formatacao '%d' em vez de '%i' para aceitar numeros como 08
    getchar();

    printf("\nSeu nome: ");
    fgets(aux.nome, TSTR, stdin);
    aux.nome[strlen(aux.nome) - 1] = '\0';
    // remocao do '\n' no final da string para nao ficar no final da string e pular uma linha se for imprimido no terminal ou atrapalhar na comparacao de duas string, ja que o '\n' eh um caracter
    maiuscula(aux.nome);

    aux.status = 1;

    aux.viatura = 0;

    ocorrencias[qtdocorrencias] = aux;
    qtdocorrencias++;
}

void dados_ocorrencia(struct ocorrencia o) {
    printf("\n// ===== // ===== // ===== // ===== //\n");
    printf("\nCodigo (Ocorrencia): %i\n", o.codigo);

    if (o.tipo == 0) {
        printf("\nTipo: Assalto\n");
    }
    else if (o.tipo == 1) {
        printf("\nTipo: Latrocinio\n");
    }
    else if (o.tipo == 2) {
        printf("\nTipo: Roubo\n");
    }
    else if (o.tipo == 3) {
        printf("\nTipo: Furto\n");
    }
    else if (o.tipo == 4) {
        printf("\nTipo: Acidente de transito\n");
    }
    else if (o.tipo == 5) {
        printf("\nTipo: Outro\n");
    }

    printf("\nData: %d/%d/%d\n", o.data.dia, o.data.mes, o.data.ano);
    printf("\nNome: %s\n", o.nome);

    if (o.status == 0) {
        printf("\nStatus: Atendida\n");
    }
    else if (o.status == 1) {
        printf("\nStatus: Pendente\n");
    }

    if (o.viatura > 0) {
        printf("\nCodigo (Viatura): %i\n", o.viatura);
        printf("\n// ===== // ===== // ===== // ===== //\n");
    }
    else {
        printf("\nCodigo (Viatura): Aguardando viatura\n");
        printf("\n// ===== // ===== // ===== // ===== //\n");
    }
    
}

void cadastrados_ocorrencia(void) {
    printf("\n===== OCORRENCIA(S) CADASTRADA(S) =====\n");
    for (int i = 0; i < qtdocorrencias; i++) {
        dados_ocorrencia(ocorrencias[i]);
    }
}

void atendidas_ocorrencia(void) {
    printf("\n===== OCORRENCIA(S) ATENDIDA(S) =====\n");
    for (int i = 0; i < qtdocorrencias; i++) {
        if (ocorrencias[i].status == 0) {
            dados_ocorrencia(ocorrencias[i]);
        }
    }
}

void pendentes_ocorrencia(void) {
    printf("\n===== OCORRENCIA(S) PENDENTE(S) =====\n");
    for (int i = 0; i < qtdocorrencias; i++) {
        if (ocorrencias[i].status == 1) {
            dados_ocorrencia(ocorrencias[i]);
        }
    }
}

int localizar_ocorrencia(int codigo) {
    for (int i = 0; i < qtdocorrencias; i++) {
        if (codigo == ocorrencias[i].codigo) {
            return i;
        }
    }
    return - 1;
}

void localizar_codigo_ocorrencia(void) {
    int cod;
    int pos;

    printf("\nLocalizar codigo: ");
    scanf("%i", &cod);

    pos = localizar_ocorrencia(cod);

    if (pos >= 0) {
        dados_ocorrencia(ocorrencias[pos]);
    }
    else {
        printf("\n===== CODIGO INEXISTENTE =====\n");
    }
}

void localizar_tipo_ocorrencia(void) {
    int tipo;

    printf("\nLocalizar tipo (0 = Assalto, 1 = Latrocinio, 2 = Roubo, 3 = Furto, 4 = Acidente de transito, 5 = Outro): ");
    scanf("%i", &tipo);

    printf("\n===== TIPO ENCONTRADO =====\n");

    for (int i = 0; i < qtdocorrencias; i++) {
        if (tipo == ocorrencias[i].tipo) {
            dados_ocorrencia(ocorrencias[i]);
        }
    }
}

void sub_menu_atendimento(void) {
    int opc;

    do {
        opc = menu_atendimento();
        switch(opc) {
            case 1:
                atender_ocorrencia_atendimento();
                break;

            case 2:
                listar_ocorrencia_viatura_atendimento();
                break;

            case 3:
                listar_ocorrencia_tipo_atendimento();
                break;
            
            case 4:
                listar_ocorrencia_data_atendimento();
                break;
            
            case 0:
                printf("\n===== VOLTAR =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc != 0);
}

int menu_atendimento(void) {
    int opc;

    printf("\n\n===== ATENDIMENTO DE OCORRENCIA =====\n\n");
    printf("\n1 - Atender uma ocorrencia pendente\n");
    printf("\n2 - Listar ocorrencias atendidas por uma determinada viatura\n");
    printf("\n3 - Listar ocorrencias atendidas por tipo\n");
    printf("\n4 - Listar ocorrencias atendidas por intervalo de data\n");
    printf("\n0 - Voltar\n");
    printf("\nusr::");

    scanf("%i", &opc);
    getchar();

    return opc;
}

void atender_ocorrencia_atendimento(void) {
    int cod;
    int viatura;
    int posc;
    int posv;

    pendentes_ocorrencia();

    printf("\nCodigo (ocorrencia): ");
    scanf("%i", &cod);

    ativas_frota();

    printf("\nCodigo (viatura): ");
    scanf("%i", &viatura);

    posc = localizar_ocorrencia(cod);
    posv = localizar_frota(viatura);

    // verifica se existe ocorrencias com este codigo E se existe viaturas com este codigo E se o status eh "pendente" E a situacao eh "ativa". Se qualquer uma dessas verificacoes der falsa ele nao precisa continuar verificando ja que estao ligadas por E e para o E validar todas as verificacoes precisam ser verdadeiras. se o codigo nao existir a posicao eh -1 que eh uma posicao invalida. como o E para no primeiro falso, o ">= 0" garante que o vetor so eh acessado com uma posicao valida
    if (posc >= 0 && posv >= 0 && ocorrencias[posc].status == 1 && frota[posv].situacao == 1) {
        ocorrencias[posc].status = 0;
        ocorrencias[posc].viatura = viatura;
        printf("\n===== OCORRENCIA ATENDIDA =====\n");
    }
    else {
        printf("\n===== OCORRENCIA NAO ATENDIDA =====\n");
    }

}

void listar_ocorrencia_viatura_atendimento(void) {
    int viatura;

    printf("\nCodigo (viatura): ");
    scanf("%i", &viatura);

    printf("\n===== OCORRENCIA(S) ENCONTRADA(S) =====\n");

    for (int i = 0; i < qtdocorrencias; i++) {
        if (viatura == ocorrencias[i].viatura) {
            dados_ocorrencia(ocorrencias[i]);
        }
    }
}

void listar_ocorrencia_tipo_atendimento(void) {
    int tipo;

    printf("\nLocalizar tipo (0 = Assalto, 1 = Latrocinio, 2 = Roubo, 3 = Furto, 4 = Acidente de transito, 5 = Outro): ");
    scanf("%i", &tipo);

    printf("\n===== TIPO ENCONTRADO =====\n");

    for (int i = 0; i < qtdocorrencias; i++) {
        if (tipo == ocorrencias[i].tipo && ocorrencias[i].status == 0) {
            dados_ocorrencia(ocorrencias[i]);
        }
    }
}

void listar_ocorrencia_data_atendimento(void) {
    struct data inicial;
    struct data final;
    struct data aux;
    
    printf("\nData inicial (dd/mm/aaaa): ");
    scanf("%d/%d/%d", &inicial.dia, &inicial.mes, &inicial.ano);
    getchar();

    printf("\nData final (dd/mm/aaaa): ");
    scanf("%d/%d/%d", &final.dia, &final.mes, &final.ano);
    getchar();

    printf("\n===== OCORRENCIA(S) ENCONTRADA(S) =====\n");

    for (int i = 0; i < qtdocorrencias; i++) {
        aux = ocorrencias[i].data;

        // comecar comparando o ano primeiro, ja que se o ano (da ocorrencia) for maior/menor do que o inicial/final (ano inicial/final digitado pelo usuario) o if nao precisa percorrer todas as verificacoes porque sao "ou". apenas o dia usa sinal de '>=' ou '<=' ja que se o ano e o mes sao iguais, o dia da ocorrencia, tambem entra na verificacao do usuario
        if (ocorrencias[i].status == 0 &&
            ((aux.ano > inicial.ano) || 
            (aux.ano == inicial.ano && aux.mes > inicial.mes) || 
            (aux.ano == inicial.ano && aux.mes == inicial.mes && aux.dia >= inicial.dia)) && 
            ((aux.ano < final.ano) || 
            (aux.ano == final.ano && aux.mes < final.mes) ||
            (aux.ano == final.ano && aux.mes == final.mes && aux.dia <= final.dia))) {
            dados_ocorrencia(ocorrencias[i]);
        }
    }
}
