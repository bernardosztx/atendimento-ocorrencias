#include "../include/utils.h"
#include "../include/tipos.h"
#include <ctype.h>

void maiuscula(str string) {
    for (int i = 0; i < strlen(string); i++) {
        *(string + i) = toupper(*(string + i));
    }
}

FILE *escolher_saida(void) {
    int opc;
    str nome;
    FILE *fp = NULL;

    printf("\n1 - Mostrar na tela\n");
    printf("\n2 - Salvar em arquivo .csv\n");
    printf("\nusr::");
    scanf("%i", &opc);
    getchar();

    if (opc == 2) {
        printf("\nNome do arquivo (ex: relatorio.csv): ");
        fgets(nome, TSTR, stdin);
        nome[strlen(nome) - 1] = '\0';

        fp = fopen(nome, "w");

        if (fp) return fp;

        printf("\n===== ERRO AO CRIAR ARQUIVO, MOSTRANDO NA TELA =====\n");
    }

    return stdout;
}

void fechar_saida(FILE *fp) {
    if (fp != stdout) {
        fclose(fp);
        printf("\n===== ARQUIVO SALVO =====\n");
    }
}