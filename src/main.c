#include "../include/menus.h"
#include "../include/listas.h"
#include "../include/arquivos.h"

int main() {
    int opc_principal;
    controle_viaturas_t frota;
    controle_ocorrencias_t ocorrencias;

    inicializar_viatura(&frota);
    inicializar_ocorrencia(&ocorrencias);

    ler_viaturas(&frota);
    ler_ocorrencias(&ocorrencias);

    do {
        opc_principal = menu_principal();
        
        switch (opc_principal) {
            case 1: 
                sub_menu_frota(&frota, &ocorrencias);
                break;

            case 2:
                sub_menu_ocorrencia(&ocorrencias);
                break;

            case 3:
                sub_menu_atendimento(&frota, &ocorrencias);
                break;

            case 4:
                exportar_dados_viaturas_html(frota.primeiro);
                exportar_dados_ocorrencias_html(ocorrencias.primeiro);
                printf("\n===== DADOS EXPORTADOS PARA HTML =====\n");
                break;
                
            case 0:
                printf("\n===== PROGRAMA ENCERRADO =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc_principal != 0);

    salvar_viaturas(frota.primeiro);
    salvar_ocorrencias(ocorrencias.primeiro);

    liberar_viaturas(&frota);
    liberar_ocorrencias(&ocorrencias);
    
    return 0;
}