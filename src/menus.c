#include "../include/menus.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
#include "../include/consultas.h"
#include "../include/utils.h"

int menu_principal(void) {
    int opc;

    printf("\n\n===== MENU PRINCIPAL =====\n\n");
    printf("\n1 - Cadastro de frotas\n");
    printf("\n2 - Cadastro de ocorrencia\n");
    printf("\n3 - Atendimento de ocorrencia\n");
    printf("\n4 - Exportar dados para HTML\n");
    printf("\n0 - Encerrar o programa\n");
    printf("\nusr::");

    scanf("%i", &opc);
    getchar(); // previne a proxima funcao, que consiga ler char, de armazenar o '\n'

    return opc;
}

// FROTA
int menu_frota(void) {
    int opc;

    printf("\n\n===== CADASTRO DE FROTA =====\n\n");
    printf("\n1 - Incluir nova viatura\n");
    printf("\n2 - Listar todas as viaturas\n");
    printf("\n3 - Listar viaturas ativas\n");
    printf("\n4 - Listar viaturas por modelo\n");
    printf("\n5 - Dar baixa em uma viatura\n");
    printf("\n6 - Consultar viatura por codigo\n");
    printf("\n7 - Excluir viatura\n");
    printf("\n0 - Voltar\n");
    printf("\nusr::");

    scanf("%i", &opc);
    getchar();

    return opc;
}

void sub_menu_frota(controle_viaturas_t *frota, controle_ocorrencias_t *ocorrencias) {
    int opc;
    int codigo;
    str modelo;
    FILE *saida = NULL;

    do {
        opc = menu_frota();
        switch(opc) {
            case 1:
                inserir_no_viatura(frota, cadastrar_no_viatura(cadastrar_viatura(frota)));
                break;

            case 2:
                saida = escolher_saida();
                cadastrados_frota(frota -> primeiro, saida);
                fechar_saida(saida);
                break;

            case 3:
                saida = escolher_saida();
                ativas_frota(frota -> primeiro, saida);
                fechar_saida(saida);
                break;
            
            case 4:
                printf("\nLocalizar modelo: ");
                fgets(modelo, TSTR, stdin);
                modelo[strlen(modelo) - 1] = '\0';
                maiuscula(modelo);

                printf("\n===== MODELO(S) ENCONTRADO(S) =====\n");
                localizar_modelo_frota(frota -> primeiro, modelo);
                break;

            case 5:
                printf("\nLocalizar codigo: ");
                scanf("%i", &codigo);
                getchar();

                baixa_frota(frota -> primeiro, codigo);
                break;

            case 6:
                printf("\nLocalizar codigo: ");
                scanf("%i", &codigo);
                getchar();

                localizar_codigo_frota(frota -> primeiro, codigo);
                break;

            case 7:
                printf("\nLocalizar codigo: ");
                scanf("%i", &codigo);
                getchar();

                excluir_viatura(frota, ocorrencias, localizar_frota(frota -> primeiro, codigo));

                break;
            
            case 0:
                printf("\n===== VOLTAR =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc != 0);
}

// OCORRENCIA
int menu_ocorrencia(void) {
    int opc;

    printf("\n\n===== CADASTRO DE OCORRENCIA =====\n\n");
    printf("\n1 - Incluir nova ocorrencia\n");
    printf("\n2 - Listar todas as ocorrencias\n");
    printf("\n3 - Listar ocorrencias atendidas\n");
    printf("\n4 - Listar ocorrencias pendentes\n");
    printf("\n5 - Consultar ocorrencia por codigo\n");
    printf("\n6 - Consultar ocorrencia por tipo\n");
    printf("\n7 - Excluir ocorrencia\n");
    printf("\n0 - Voltar\n");
    printf("\nusr::");

    scanf("%i", &opc);
    getchar();

    return opc;
}

void sub_menu_ocorrencia(controle_ocorrencias_t *ocorrencias) {
    int opc;
    int codigo;
    int tipo;
    FILE *saida = NULL;

    do {
        opc = menu_ocorrencia();
        switch(opc) {
            case 1:
                inserir_no_ocorrencia(ocorrencias, cadastrar_no_ocorrencia(cadastrar_ocorrencia(ocorrencias)));
                break;

            case 2:
                saida = escolher_saida();
                cadastrados_ocorrencia(ocorrencias -> primeiro, saida);
                fechar_saida(saida);
                break;

            case 3:
                saida = escolher_saida();
                atendidas_ocorrencia(ocorrencias -> primeiro, saida);
                fechar_saida(saida);
                break;
            
            case 4:
                saida = escolher_saida();
                pendentes_ocorrencia(ocorrencias -> primeiro, saida);
                fechar_saida(saida);
                break;

            case 5:
                printf("\nLocalizar codigo: ");
                scanf("%i", &codigo);
                getchar();

                localizar_codigo_ocorrencia(ocorrencias -> primeiro, codigo);
                break;

            case 6:
                printf("\nLocalizar tipo (0 = Assalto, 1 = Latrocinio, 2 = Roubo, 3 = Furto, 4 = Acidente de transito, 5 = Outro): ");
                scanf("%i", &tipo);
                getchar();

                localizar_tipo_ocorrencia(ocorrencias -> primeiro, tipo);
                break;

            case 7:
                printf("\nLocalizar codigo: ");
                scanf("%i", &codigo);
                getchar();

                excluir_ocorrencia(ocorrencias, localizar_ocorrencia(ocorrencias -> primeiro, codigo));

                break;
            
            case 0:
                printf("\n===== VOLTAR =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc != 0);
}

// ATENDIMENTO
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

void sub_menu_atendimento(controle_viaturas_t *frota, controle_ocorrencias_t *ocorrencias) {
    int opc;
    FILE *saida = NULL;

    do {
        opc = menu_atendimento();
        switch(opc) {
            case 1:
                atender_ocorrencia_atendimento(frota->primeiro, ocorrencias->primeiro);
                break;

            case 2:
                saida = escolher_saida();
                listar_ocorrencia_viatura_atendimento(ocorrencias->primeiro, saida);
                fechar_saida(saida);
                break;

            case 3:
                saida = escolher_saida();
                listar_ocorrencia_tipo_atendimento(ocorrencias->primeiro, saida);
                fechar_saida(saida);
                break;
            
            case 4:
                saida = escolher_saida();
                listar_ocorrencia_data_atendimento(ocorrencias->primeiro, saida);
                fechar_saida(saida);
                break;
            
            case 0:
                printf("\n===== VOLTAR =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc != 0);
}