#ifndef CURSOR_H
#define CURSOR_H

#include <stdbool.h>

#define N 2000000
#define MAX_PUNTOS 250000
#define MAX_POLIGONOS 1000

// Estructura de Punto (movida aquí para usarla como dato)
typedef struct {
    double x;
    double y;
} Punto;

typedef Punto dato;

typedef struct {
    dato d;
    int siguiente;
} Nodo;

typedef struct {
    int l;
    int ultimo;
    int tamano;
} Lista;

extern Nodo cursor[N];

void inicializa_cursor(void);
void inicializa_lista(Lista *L);
int inserta_final(dato d, Lista *L);
dato recupera(int p, Lista *L);
int anterior(int p, Lista *L);
void anula(Lista *L);
int busca(dato d, Lista *L);
int borra(int p, Lista *L);

// Funciones de utilidad para visualización
void imprime_lista(Lista *L, const char *nombre);
int tamano_lista(Lista *L);
bool esta_vacia(Lista *L);

#endif
