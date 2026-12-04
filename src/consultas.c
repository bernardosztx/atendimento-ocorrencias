#include "../include/consultas.h"
#include "../include/tipos.h"
#include "../include/relatorios.h"

no_viatura_t *localizar_frota(no_viatura_t *lista, int pos) {
    if (!lista) return NULL;

    if (pos == lista -> viatura.codigo) return lista;
    
    return *localizar_frota(lista -> prox, pos);
}

void localizar_codigo_frota(no_viatura_t *lista, int codigo) {
    if(localizar_frota(lista, codigo)) dados_frota(lista -> viatura, stdout);
}

void localizar_modelo_frota(no_viatura_t *lista, str modelo) {
    while (lista) {
        if (!strcmp(modelo, lista -> viatura.modelo)) return lista;
    }

    return NULL;
}

baixa_frota(no_viatura_t *lista, int codigo) {
    if(localizar_frota(lista, codigo)) {
        lista -> viatura.situacao = 0;
        printf("\n===== BAIXA EFETUADA =====\n");
    }
    else {printf("\n===== CODIGO INEXISTENTE =====\n");}
}

// OCORRENCIA
no_ocorrencia_t *localizar_ocorrencia(no_ocorrencia_t *lista, int pos) {
    while (lista) {
        if (pos == lista -> ocorrencia.codigo) return lista;
    }

    return NULL;
}

void localizar_codigo_ocorrencia(no_ocorrencia_t *lista, int codigo) {
    if (localizar_ocorrencia(lista, codigo)) dados_ocorrencia(lista -> ocorrencia, stdout);
}

void localizar_tipo_ocorrencia(no_ocorrencia_t *lista, int tipo) {
    while (lista) {
        if (tipo == lista -> ocorrencia.tipo) return lista;
    }
}

void atender_ocorrencia_atendimento(no_viatura_t *frota, no_ocorrencia_t *ocorrencias) {
    int cod;
    int viatura;
    int *posc;
    int *posv;
    
    pendentes_ocorrencia(ocorrencias);

    printf("\nCodigo (ocorrencia): ");
    scanf("%i", &cod);

    ativas_frota(frota);

    printf("\nCodigo (viatura): ");
    scanf("%i", &viatura);

    posc = localizar_ocorrencia(ocorrencias ,cod);
    posv = localizar_frota(frota, viatura);

    // verifica se existe ocorrencias com este codigo E se existe viaturas com este codigo E se o status eh "pendente" E a situacao eh "ativa". Se qualquer uma dessas verificacoes der falsa ele nao precisa continuar verificando ja que estao ligadas por E e para o E validar todas as verificacoes precisam ser verdadeiras. se o codigo nao existir a posicao eh NULL que eh uma posicao invalida. como o E para no primeiro falso, o "!= NULL" garante que o vetor so eh acessado com uma posicao valida
    if (posc != NULL && posv != NULL && ocorrencias -> ocorrencia.status == 1 && frota -> viatura.situacao == 1) {
        ocorrencias -> ocorrencia.status = 0;
        ocorrencias -> ocorrencia.viatura = viatura;
        printf("\n===== OCORRENCIA ATENDIDA =====\n");
    }
    else {printf("\n===== OCORRENCIA NAO ATENDIDA =====\n");}
}