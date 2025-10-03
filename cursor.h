#ifndef CURSOR_H
#define CURSOR_H

#include <stdbool.h>

// Constantes
#define N 500000
#define MAX_PUNTOS 250000
#define MAX_POLIGONOS 1000

// Tipos de datos
typedef int dato;

typedef struct {
    dato d;
    int siguiente;
} Nodo;

typedef struct {
    int l;       // índice al primer elemento
    int tamano;  // número de elementos
} Lista;

// Variables globales del cursor
extern Nodo cursor[N];

// Funciones del cursor
void inicializa_cursor(void);
void inicializa_lista(Lista *L);
int inserta_final(dato d, Lista *L);
dato recupera(int p, Lista *L);
int anterior(int p, Lista *L);
void anula(Lista *L);
int busca(dato d, Lista *L);
int borra(int p, Lista *L);

#endif // CURSOR_H
