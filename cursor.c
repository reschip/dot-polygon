#include <stdio.h>
#include <stdlib.h>
#include "cursor.h"

// Variables globales del cursor
Nodo cursor[N];
static int siguiente_libre = 0;

// Inicializa el cursor
void inicializa_cursor(void) {
    for (int i = 0; i < N; i++) {
        cursor[i].siguiente = -1;
    }
    siguiente_libre = 0;
}

// Inicializa la lista vacía
void inicializa_lista(Lista *L) {
    L->l = -1;
    L->tamano = 0;
}

// Función para insertar un elemento al final de la lista (optimizada)
int inserta_final(dato d, Lista *L) {
    if (L->tamano >= N || siguiente_libre >= N) {
        printf("Error: lista llena\n");
        return -1;
    }
    
    // Usar el siguiente nodo libre directamente
    int nodo_libre = siguiente_libre++;
    
    cursor[nodo_libre].d = d;
    cursor[nodo_libre].siguiente = -1;
    
    if (L->l == -1) {
        // Lista vacía
        L->l = nodo_libre;
    } else {
        // Buscar el último nodo
        int actual = L->l;
        while (cursor[actual].siguiente != -1) {
            actual = cursor[actual].siguiente;
        }
        cursor[actual].siguiente = nodo_libre;
    }
    
    L->tamano++;
    return L->tamano - 1;
}

// Recupera el dato en la posición p (0-indexado)
dato recupera(int p, Lista *L) {
    if (p >= L->tamano || p < 0) {
        printf("Error: fuera de rango\n");
        return -1; // valor inválido
    }

    int i = L->l;
    int cont = 0;

    while (cont < p) {
        i = cursor[i].siguiente;
        cont++;
    }
    return cursor[i].d;
}

// Retorna el índice del anterior a p
int anterior(int p, Lista *L) {
    if (p <= 0 || p >= L->tamano) return -1;

    int i = L->l;
    int cont = 0;

    while (cont < p - 1) {
        i = cursor[i].siguiente;
        cont++;
    }
    return i;
}

// Anula (vacía) la lista
void anula(Lista *L) {
    int i = L->l, tmp;

    while (i != -1) {
        tmp = cursor[i].siguiente;
        cursor[i].siguiente = -1;
        i = tmp;
    }
    L->tamano = 0;
    L->l = -1;
}

// Busca un dato y devuelve su índice, -1 si no está
int busca(dato d, Lista *L) {
    int i = L->l;

    while (i != -1) {
        if (cursor[i].d == d) {
            return i;
        }
        i = cursor[i].siguiente;
    }
    return -1;
}

// Borra el nodo en posición p
int borra(int p, Lista *L) {
    if (p < 0 || p >= L->tamano) return -1;

    if (p == 0) {  // borrar el primero
        int tmp = L->l;
        L->l = cursor[tmp].siguiente;
        cursor[tmp].siguiente = -1;
    } else {
        int ant = anterior(p, L);
        int tmp = cursor[ant].siguiente;
        cursor[ant].siguiente = cursor[tmp].siguiente;
        cursor[tmp].siguiente = -1;
    }

    L->tamano--;
    return p;
}
