#include "libros.h"

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void removerSaltoLinea(char *cadena) {
    size_t len = strlen(cadena);
    if (len > 0 && cadena[len - 1] == '\n') {
        cadena[len - 1] = '\0';
    }
}

int existeCodigo(Libro *inventario, int cantidad, const char *codigo) {
    for (int i = 0; i < cantidad; i++) {
        if (strcmp(inventario[i].codigo_libro, codigo) == 0) return i;
    }
    return -1;
}
int existeISBN(Libro *inventario, int cantidad, const char *isbn) {
    for (int i = 0; i < cantidad; i++) {
        if (strcmp(inventario[i].isbn, isbn) == 0) return i;
    }
    return -1;
}

int validarCodigoAlfanumerico(const char *codigo) {
    int len = strlen(codigo);
    if (len < 1 || len > 15) return 0;
    for (int i = 0; i < len; i++) {
        if (isspace(codigo[i]) || !isalnum(codigo[i])) return 0;
    }
    return 1;
}