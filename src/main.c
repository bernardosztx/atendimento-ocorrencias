#include "../include/menus.h"
#include "../include/listas.h"

int main() {
    int opc_principal;
    controle_viaturas_t frota;
    controle_ocorrencias_t ocorrencias;

    inicializar_viatura(&frota);
    inicializar_ocorrencia(&ocorrencias);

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

            case 0:
                printf("\n===== PROGRAMA ENCERRADO =====\n");
                break;

            default: printf("\n===== ENTRADA INVALIDA =====\n");
        }
    } while (opc_principal != 0);    
    
    return 0;
}