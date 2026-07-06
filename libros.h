#ifndef LIBROS_H
#define LIBROS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct {
    char codigo_libro[16];
    char titulo[100];
    char clasificacion[50];
    char autor_principal[100];
    char isbn[20];
    int stock;
} Libro;

void limpiarBuffer();
void removerSaltoLinea(char *cadena);
int existeCodigo(Libro *inventario, int cantidad, const char *codigo);
int existeISBN(Libro *inventario, int cantidad, const char *isbn);
int validarCodigoAlfanumerico(const char *codigo);
void registrarLibro(Libro **inventario, int *cantidad);
void listarLibros(Libro *inventario, int cantidad);
void buscarLibro(Libro *inventario, int cantidad);
void actualizarLibro(Libro *inventario, int cantidad);
void eliminarLibro(Libro **inventario, int *cantidad);


void consultarStock(Libro *inventario, int cantidad);
void actualizarStock(Libro *inventario, int cantidad);
void menuStock(Libro *inventario, int cantidad);
void reportes(Libro *inventario, int cantidad);


void cargarDesdeCSV(Libro **inventario, int *cantidad);
void guardarEnCSV(Libro *inventario, int cantidad);

#endif