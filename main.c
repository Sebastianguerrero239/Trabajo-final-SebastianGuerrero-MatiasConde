#include <stdio.h>
#include <stdlib.h>
#include "libros.h"

int main() {
    Libro *inventario = NULL;
    int total_libros = 0;
    int opcion;

    printf("==========================================\n");
    printf("    SISTEMA DE GESTION DE LIBRERIA\n");
    printf("==========================================\n");
    cargarDesdeCSV(&inventario, &total_libros);

    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Registrar libro\n");
        printf("2. Listar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar libro\n");
        printf("5. Eliminar libro\n");
        printf("6. Consultar / Modificar stock\n");
        printf("7. Reportes\n");
        printf("8. Guardar cambios\n");
        printf("9. Salir\n");
        printf("Seleccione una opcion: ");
        
        if(scanf("%d", &opcion) != 1) {
            limpiarBuffer();
            opcion = -1; // Fuerza repetición
        } else {
            limpiarBuffer();
        }
        switch (opcion) {
            case 1: registrarLibro(&inventario, &total_libros); break;
            case 2: listarLibros(inventario, total_libros); break;
            case 3: buscarLibro(inventario, total_libros); break;
            case 4: actualizarLibro(inventario, total_libros); break;
            case 5: eliminarLibro(&inventario, &total_libros); break;
            case 6: menuStock(inventario, total_libros); break;
            case 7: reportes(inventario, total_libros); break;
            case 8: guardarEnCSV(inventario, total_libros); break;
            case 9:
                guardarEnCSV(inventario, total_libros);
                printf("Saliendo del sistema. Memoria liberada.\n");
                break;
            default:
                printf("Opcion invalida. Intente nuevamente.\n");
        }
    } while (opcion != 9);
    if (inventario != NULL) {
        free(inventario);
    }

    return 0;
}