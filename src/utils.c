#include "../include/utils.h"
#include "../include/tipos.h"
#include <ctype.h>

void maiuscula(str string) {
    for (int i = 0; i < strlen(string); i++) {
        *(string + i) = toupper(*(string + i));
    }
}