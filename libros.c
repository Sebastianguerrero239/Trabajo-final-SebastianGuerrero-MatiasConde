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

void cargarDesdeCSV(Libro **inventario, int *cantidad) {
    FILE *archivo = fopen("libros.csv", "r");
    if (!archivo) {
        printf("No se encontro un archivo previo. Se iniciara un inventario nuevo.\n");
        return;
    }

    char linea[300];
    while (fgets(linea, sizeof(linea), archivo)) {
        removerSaltoLinea(linea);
        Libro nuevoLibro;
        char *token = strtok(linea, ",");
        if (token) strcpy(nuevoLibro.codigo_libro, token);
        token = strtok(NULL, ",");
        if (token) strcpy(nuevoLibro.titulo, token);
        token = strtok(NULL, ",");
        if (token) strcpy(nuevoLibro.clasificacion, token);
        token = strtok(NULL, ",");
        if (token) strcpy(nuevoLibro.autor_principal, token);
        token = strtok(NULL, ",");
        if (token) strcpy(nuevoLibro.isbn, token);
        token = strtok(NULL, ",");
        if (token) nuevoLibro.stock = atoi(token);

        *inventario = realloc(*inventario, (*cantidad + 1) * sizeof(Libro));
        (*inventario)[*cantidad] = nuevoLibro;
        (*cantidad)++;
    }
    fclose(archivo);
    printf("Datos cargados correctamente: %d libros.\n", *cantidad);
}
void guardarEnCSV(Libro *inventario, int cantidad) {
    FILE *archivo = fopen("libros.csv", "w");
    if (!archivo) {
        printf("Error: No se pudo guardar el archivo.\n");
        return;
    }
    for (int i = 0; i < cantidad; i++) {
        fprintf(archivo, "%s,%s,%s,%s,%s,%d\n",
                inventario[i].codigo_libro,
                inventario[i].titulo,
                inventario[i].clasificacion,
                inventario[i].autor_principal,
                inventario[i].isbn,
                inventario[i].stock);
    }
    fclose(archivo);
    printf("Cambios guardados correctamente en libros.csv.\n");
}
