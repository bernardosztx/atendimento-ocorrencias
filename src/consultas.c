#include "../include/consultas.h"
#include "../include/relatorios.h"

no_viatura_t *localizar_frota(no_viatura_t *lista, int codigo) {
    if (!lista) return NULL;

    if (codigo == lista -> viatura.codigo) return lista;
    
    return localizar_frota(lista -> prox, codigo);
}

void localizar_codigo_frota(no_viatura_t *lista, int codigo) {
    no_viatura_t *no = localizar_frota(lista, codigo);

    if (no) dados_frota(no -> viatura, stdout);

    else {printf("\n===== CODIGO INEXISTENTE =====\n");}
}

void localizar_modelo_frota(no_viatura_t *lista, str modelo) {
    while (lista) {
        if (!strcmp(modelo, lista -> viatura.modelo)) dados_frota(lista -> viatura, stdout);

        lista = lista -> prox;
    }
}

void baixa_frota(no_viatura_t *lista, int codigo) {
    no_viatura_t *no = localizar_frota(lista, codigo);

    if (no) {
        no -> viatura.situacao = 0;
        printf("\n===== BAIXA EFETUADA =====\n");
    }

    else {printf("\n===== CODIGO INEXISTENTE =====\n");}
}

// OCORRENCIA
no_ocorrencia_t *localizar_ocorrencia(no_ocorrencia_t *lista, int codigo) {
    while (lista) {
        if (codigo == lista -> ocorrencia.codigo) return lista;

        lista = lista -> prox;
    }

    return NULL;
}

void localizar_codigo_ocorrencia(no_ocorrencia_t *lista, int codigo) {
    no_ocorrencia_t *no = localizar_ocorrencia(lista, codigo);

    if (no) dados_ocorrencia(no -> ocorrencia, stdout);
    
    else {printf("\n===== CODIGO INEXISTENTE =====\n");}
}

void localizar_tipo_ocorrencia(no_ocorrencia_t *lista, int tipo) {
    while (lista) {
        if (tipo == lista -> ocorrencia.tipo) dados_ocorrencia(lista -> ocorrencia, stdout);

        lista = lista -> prox;
    }
}

void atender_ocorrencia_atendimento(no_viatura_t *frota, no_ocorrencia_t *ocorrencias) {
    int cod;
    int viatura;
    no_viatura_t *posv;
    no_ocorrencia_t *posc;
    
    pendentes_ocorrencia(ocorrencias, stdout);

    printf("\nCodigo (ocorrencia): ");
    scanf("%i", &cod);

    ativas_frota(frota, stdout);

    printf("\nCodigo (viatura): ");
    scanf("%i", &viatura);

    posc = localizar_ocorrencia(ocorrencias ,cod);
    posv = localizar_frota(frota, viatura);

    // verifica se existe ocorrencias com este codigo E se existe viaturas com este codigo E se o status eh "pendente" E a situacao eh "ativa". Se qualquer uma dessas verificacoes der falsa ele nao precisa continuar verificando ja que estao ligadas por E e para o E validar todas as verificacoes precisam ser verdadeiras. se o codigo nao existir o noh eh NULL que eh um endereco invalido. como o E para no primeiro falso, o "!= NULL" garante que o ponteiro so eh acessado com um noh valido
    if (posc != NULL && posv != NULL && posc -> ocorrencia.status == 1 && posv -> viatura.situacao == 1) {
        posc -> ocorrencia.status = 0;
        posc -> ocorrencia.viatura = viatura;
        printf("\n===== OCORRENCIA ATENDIDA =====\n");
    }
    
    else {printf("\n===== OCORRENCIA NAO ATENDIDA =====\n");}
}