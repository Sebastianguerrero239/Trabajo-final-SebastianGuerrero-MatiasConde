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
void registrarLibro(Libro **inventario, int *cantidad) {
    Libro nuevo;
    printf("\n--- REGISTRAR LIBRO ---\n");

    do {
        printf("Codigo del libro (unico, alfanumerico, sin espacios, 1-15 carac.): ");
        fgets(nuevo.codigo_libro, sizeof(nuevo.codigo_libro), stdin);
        removerSaltoLinea(nuevo.codigo_libro);
        if (!validarCodigoAlfanumerico(nuevo.codigo_libro) || existeCodigo(*inventario, *cantidad, nuevo.codigo_libro) != -1) {
            printf("Codigo invalido o ya existe. Intente de nuevo.\n");
        } else break;
    } while (1);

    do {
        printf("Titulo: ");
        fgets(nuevo.titulo, sizeof(nuevo.titulo), stdin);
        removerSaltoLinea(nuevo.titulo);
    } while (strlen(nuevo.titulo) == 0);

    printf("Clasificacion (novela, ciencia, etc.): ");
    fgets(nuevo.clasificacion, sizeof(nuevo.clasificacion), stdin);
    removerSaltoLinea(nuevo.clasificacion);

    do {
        printf("Autor principal: ");
        fgets(nuevo.autor_principal, sizeof(nuevo.autor_principal), stdin);
        removerSaltoLinea(nuevo.autor_principal);
    } while (strlen(nuevo.autor_principal) == 0);

    do {
        printf("ISBN (unico): ");
        fgets(nuevo.isbn, sizeof(nuevo.isbn), stdin);
        removerSaltoLinea(nuevo.isbn);
        if (strlen(nuevo.isbn) == 0 || existeISBN(*inventario, *cantidad, nuevo.isbn) != -1) {
            printf("ISBN invalido o ya existe. Intente de nuevo.\n");
        } else break;
    } while (1);

    do {
        printf("Stock disponible: ");
        if (scanf("%d", &nuevo.stock) != 1 || nuevo.stock < 0) {
            printf("El stock debe ser un numero mayor o igual a 0.\n");
            limpiarBuffer();
        } else {
            limpiarBuffer();
            break;
        }
    } while (1);

    *inventario = realloc(*inventario, (*cantidad + 1) * sizeof(Libro));
    (*inventario)[*cantidad] = nuevo;
    (*cantidad)++;
    printf("Libro registrado exitosamente.\n");
}

void listarLibros(Libro *inventario, int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }
    printf("\n--- LISTADO DE LIBROS ---\n");
    printf("%-15s %-30s %-20s %-25s %-15s %-5s\n", "CODIGO", "TITULO", "CLASIFICACION", "AUTOR", "ISBN", "STOCK");
    for (int i = 0; i < cantidad; i++) {
        printf("%-15s %-30.30s %-20.20s %-25.25s %-15s %-5d\n",
               inventario[i].codigo_libro, inventario[i].titulo, inventario[i].clasificacion,
               inventario[i].autor_principal, inventario[i].isbn, inventario[i].stock);
    }
}

void buscarLibro(Libro *inventario, int cantidad) {
    if (cantidad == 0) {
        printf("Inventario vacio.\n");
        return;
    }
    int opcion;
    char termino[100];
    printf("\n--- BUSCAR LIBRO ---\n");
    printf("1. Por Codigo\n2. Por Titulo\n3. Por Clasificacion\n4. Por Autor\n5. Por ISBN\nSeleccione opcion: ");
    scanf("%d", &opcion);
    limpiarBuffer();

    printf("Ingrese termino de busqueda: ");
    fgets(termino, sizeof(termino), stdin);
    removerSaltoLinea(termino);

    int encontrado = 0;
    for (int i = 0; i < cantidad; i++) {
        int match = 0;
        switch (opcion) {
            case 1: if (strcmp(inventario[i].codigo_libro, termino) == 0) match = 1; break;
            case 2: if (strstr(inventario[i].titulo, termino) != NULL) match = 1; break;
            case 3: if (strstr(inventario[i].clasificacion, termino) != NULL) match = 1; break;
            case 4: if (strstr(inventario[i].autor_principal, termino) != NULL) match = 1; break;
            case 5: if (strcmp(inventario[i].isbn, termino) == 0) match = 1; break;
            default: printf("Opcion invalida.\n"); return;
        }
        if (match) {
            printf("\nEncontrado:\nCodigo: %s | Titulo: %s | Autor: %s | ISBN: %s | Stock: %d\n",
                   inventario[i].codigo_libro, inventario[i].titulo, inventario[i].autor_principal, inventario[i].isbn, inventario[i].stock);
            encontrado = 1;
        }
    }
    if (!encontrado) printf("No se encontraron coincidencias.\n");
}

void actualizarLibro(Libro *inventario, int cantidad) {
    char codigo[16];
    printf("\nIngrese el codigo del libro a actualizar: ");
    fgets(codigo, sizeof(codigo), stdin);
    removerSaltoLinea(codigo);

    int index = existeCodigo(inventario, cantidad, codigo);
    if (index == -1) {
        printf("Libro no encontrado.\n");
        return;
    }

    printf("Libro actual: %s - %s\n", inventario[index].codigo_libro, inventario[index].titulo);
    printf("Ingrese nuevo titulo (o Enter para mantener el actual): ");
    char temp[100];
    fgets(temp, sizeof(temp), stdin);
    removerSaltoLinea(temp);
    if (strlen(temp) > 0) strcpy(inventario[index].titulo, temp);

    printf("Ingrese nuevo ISBN (o Enter para mantener el actual): ");
    fgets(temp, sizeof(temp), stdin);
    removerSaltoLinea(temp);
    if (strlen(temp) > 0) {
        if (existeISBN(inventario, cantidad, temp) == -1) {
            strcpy(inventario[index].isbn, temp);
        } else {
            printf("Error: Ese ISBN ya pertenece a otro libro. No se modifico.\n");
        }
    }
    printf("Actualizacion completada.\n");
}

void eliminarLibro(Libro **inventario, int *cantidad) {
    char codigo[16];
    printf("\nIngrese el codigo del libro a eliminar: ");
    fgets(codigo, sizeof(codigo), stdin);
    removerSaltoLinea(codigo);

    int index = existeCodigo(*inventario, *cantidad, codigo);
    if (index == -1) {
        printf("Libro no encontrado.\n");
        return;
    }
    printf("Seguro que desea eliminar '%s'? (S/N): ", (*inventario)[index].titulo);
    char conf;
    scanf("%c", &conf);
    limpiarBuffer();

    if (conf == 'S' || conf == 's') {
        for (int i = index; i < *cantidad - 1; i++) {
            (*inventario)[i] = (*inventario)[i + 1];
        }
        (*cantidad)--;
        *inventario = realloc(*inventario, (*cantidad) * sizeof(Libro));
        printf("Libro eliminado.\n");
    } else {
        printf("Operacion cancelada.\n");
    }
}
void menuStock(Libro *inventario, int cantidad) {
    int opcion;
    printf("\n--- GESTION DE STOCK ---\n");
    printf("1. Consultar Stock (Todos los libros)\n2. Actualizar Stock (Manual)\nSeleccione opcion: ");
    if(scanf("%d", &opcion) != 1) { limpiarBuffer(); return; }
    limpiarBuffer();

    if (opcion == 1) {
        listarLibros(inventario, cantidad);
    } else if (opcion == 2) {
        char codigo[16];
        printf("Codigo del libro: ");
        fgets(codigo, sizeof(codigo), stdin);
        removerSaltoLinea(codigo);

        int idx = existeCodigo(inventario, cantidad, codigo);
        if (idx != -1) {
            int variacion;
            printf("Stock actual de '%s': %d\n", inventario[idx].titulo, inventario[idx].stock);
            printf("Ingrese valor a sumar o restar (ej. 5 o -3): ");
            scanf("%d", &variacion);
            limpiarBuffer();
            if (inventario[idx].stock + variacion < 0) {
                printf("Error: El stock no puede quedar en negativo.\n");
            } else {
                inventario[idx].stock += variacion;
                printf("Nuevo stock: %d\n", inventario[idx].stock);
            }
        } else {
            printf("Libro no encontrado.\n");
        }
    }
}
void reportes(Libro *inventario, int cantidad) {
    int opcion;
    printf("\n--- REPORTES ---\n");
    printf("1. Libros agotados (Stock 0)\n2. Libros con stock bajo\nSeleccione opcion: ");
    if(scanf("%d", &opcion) != 1) { limpiarBuffer(); return; }
    limpiarBuffer();

    if (opcion == 1) {
        printf("\n-- LIBROS AGOTADOS --\n");
        for (int i = 0; i < cantidad; i++) {
            if (inventario[i].stock == 0) printf("- %s (Codigo: %s)\n", inventario[i].titulo, inventario[i].codigo_libro);
        }
    } else if (opcion == 2) {
        int limite;
        printf("Ingrese umbral de stock bajo: ");
        scanf("%d", &limite);
        limpiarBuffer();
        printf("\n-- STOCK MENOR A %d --\n", limite);
        for (int i = 0; i < cantidad; i++) {
            if (inventario[i].stock < limite) {
                printf("- %s | Stock: %d\n", inventario[i].titulo, inventario[i].stock);
            }
        }
    }
}
