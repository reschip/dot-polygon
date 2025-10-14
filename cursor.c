#include <stdio.h>
#include <stdlib.h>
#include "cursor.h"

Nodo cursor[N];
static int siguiente_libre = 0;
static int lista_libres = -1;  // Cabeza de la lista de espacios libres

void inicializa_cursor(void) {
    // Inicializar la lista de espacios libres
    // Enlazamos todos los nodos desde MAX_PUNTOS hasta N-1
    for (int i = MAX_PUNTOS; i < N - 1; i++) {
        cursor[i].siguiente = i + 1;
    }
    cursor[N - 1].siguiente = -1;
    
    // Los primeros MAX_PUNTOS se reservan para puntos (ahora cada punto ocupa 1 posición)
    for (int i = 0; i < MAX_PUNTOS; i++) {
        cursor[i].siguiente = -1;
    }
    
    lista_libres = MAX_PUNTOS;  // Primer nodo libre
    siguiente_libre = MAX_PUNTOS;
}

void inicializa_lista(Lista *L) {
    L->l = -1;
    L->ultimo = -1;
    L->tamano = 0;
}

int inserta_final(dato d, Lista *L) {
    if (L->tamano >= N) {
        printf("Error: lista llena\n");
        return -1;
    }
    
    int nodo_libre;
    
    // Primero intentar obtener un nodo de la lista de libres
    if (lista_libres != -1) {
        nodo_libre = lista_libres;
        lista_libres = cursor[lista_libres].siguiente;  // Avanzar en la lista de libres
    } else {
        // Si no hay libres, usar espacio nuevo
        if (siguiente_libre >= N) {
            printf("Error: no hay más espacio disponible\n");
            return -1;
        }
        nodo_libre = siguiente_libre++;
    }
    
    cursor[nodo_libre].d = d;
    cursor[nodo_libre].siguiente = -1;
    
    if (L->l == -1) {
        L->l = nodo_libre;
        L->ultimo = nodo_libre;
    } else {
        cursor[L->ultimo].siguiente = nodo_libre;
        L->ultimo = nodo_libre;
    }
    
    L->tamano++;
    return L->tamano - 1;
}

dato recupera(int p, Lista *L) {
    dato error_punto = {-1.0, -1.0};  // Punto de error
    
    if (p >= L->tamano || p < 0) {
        printf("Error: fuera de rango\n");
        return error_punto;
    }

    int i = L->l;
    int cont = 0;

    while (cont < p) {
        i = cursor[i].siguiente;
        cont++;
    }
    return cursor[i].d;
}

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

void anula(Lista *L) {
    if (L->l == -1) return;  // Lista ya vacía
    
    // Encontrar el último nodo de la lista que se va a anular
    int i = L->l;
    while (cursor[i].siguiente != -1) {
        i = cursor[i].siguiente;
    }
    
    // Conectar toda la lista al inicio de la lista de libres
    cursor[i].siguiente = lista_libres;
    lista_libres = L->l;
    
    L->tamano = 0;
    L->l = -1;
    L->ultimo = -1;
}

int busca(dato d, Lista *L) {
    int i = L->l;

    while (i != -1) {
        // Comparar puntos campo por campo
        if (cursor[i].d.x == d.x && cursor[i].d.y == d.y) {
            return i;
        }
        i = cursor[i].siguiente;
    }
    return -1;
}

int borra(int p, Lista *L) {
    if (p < 0 || p >= L->tamano) return -1;

    int tmp;
    
    if (p == 0) {
        tmp = L->l;
        L->l = cursor[tmp].siguiente;
        if (L->l == -1) {
            L->ultimo = -1;
        }
    } else {
        int ant = anterior(p, L);
        tmp = cursor[ant].siguiente;
        cursor[ant].siguiente = cursor[tmp].siguiente;
        if (cursor[ant].siguiente == -1) {
            L->ultimo = ant;
        }
    }
    
    // Agregar el nodo borrado a la lista de libres
    cursor[tmp].siguiente = lista_libres;
    lista_libres = tmp;

    L->tamano--;
    return p;
}

// Funciones de utilidad para visualización
void imprime_lista(Lista *L, const char *nombre) {
    if (L == NULL) {
        printf("Lista NULL\n");
        return;
    }
    
    printf("\n=== Lista: %s ===\n", nombre);
    printf("Tamaño: %d\n", L->tamano);
    
    if (L->tamano == 0) {
        printf("Lista vacía\n");
        return;
    }
    
    printf("Inicio (l): %d, Último: %d\n", L->l, L->ultimo);
    printf("Contenido:\n");
    
    int nodo = L->l;
    int pos = 0;
    
    while (nodo != -1 && pos < L->tamano) {
        Punto p = cursor[nodo].d;
        printf("  [%d] -> Punto(%.6f, %.6f) [nodo=%d, sig=%d]\n", 
               pos, p.x, p.y, nodo, cursor[nodo].siguiente);
        nodo = cursor[nodo].siguiente;
        pos++;
    }
    
    printf("===================\n\n");
}

int tamano_lista(Lista *L) {
    if (L == NULL) return 0;
    return L->tamano;
}

bool esta_vacia(Lista *L) {
    if (L == NULL) return true;
    return L->tamano == 0;
}
