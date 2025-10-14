#include <stdio.h>
#include <math.h>
#include "geometria.h"

Lista poligonos[MAX_POLIGONOS];
int num_poligonos = 0;
int num_puntos = 0;

Punto get_punto(int idx) {
    // Ahora cada posición del cursor guarda un Punto completo
    return cursor[idx].d;
}

int agregar_punto(double x, double y) {
    if (num_puntos >= MAX_PUNTOS) {
        printf("Error: demasiados puntos (máximo %d)\n", MAX_PUNTOS);
        return -1;
    }
    
    int idx = num_puntos;
    
    // Guardar el Punto completo en una sola posición
    cursor[idx].d.x = x;
    cursor[idx].d.y = y;
    
    num_puntos++;
    return idx;
}

int agregar_poligono(int* vertices, int n) {
    if (num_poligonos >= MAX_POLIGONOS) {
        printf("Error: demasiados polígonos (máximo %d)\n", MAX_POLIGONOS);
        return -1;
    }
    if (n < 3) {
        printf("Error: polígono debe tener al menos 3 vértices\n");
        return -1;
    }
    
    inicializa_lista(&poligonos[num_poligonos]);
    
    // Ahora insertamos Puntos completos, no índices
    for (int i = 0; i < n; i++) {
        Punto p = get_punto(vertices[i]);  // Obtener el punto desde el cursor
        if (inserta_final(p, &poligonos[num_poligonos]) == -1) {
            printf("Error: no se pudo agregar vértice al polígono\n");
            return -1;
        }
    }
    
    return num_poligonos++;
}

void calcular_bounding_box(int poligono_idx, double *xmin, double *ymin, double *xmax, double *ymax) {
    if (poligono_idx < 0 || poligono_idx >= num_poligonos) {
        *xmin = *xmax = *ymin = *ymax = 0.0;
        return;
    }
    
    Lista *poly = &poligonos[poligono_idx];
    if (poly->tamano < 1) {
        *xmin = *xmax = *ymin = *ymax = 0.0;
        return;
    }
    
    // Ahora recupera devuelve Puntos directamente
    Punto p = recupera(0, poly);
    *xmin = *xmax = p.x;
    *ymin = *ymax = p.y;
    
    for (int i = 1; i < poly->tamano; i++) {
        p = recupera(i, poly);
        if (p.x < *xmin) *xmin = p.x;
        if (p.x > *xmax) *xmax = p.x;
        if (p.y < *ymin) *ymin = p.y;
        if (p.y > *ymax) *ymax = p.y;
    }
    printf("[DEBUG] Polígono %d: Bounding box: xmin=%.6f, xmax=%.6f, ymin=%.6f, ymax=%.6f\n", 
           poligono_idx, *xmin, *xmax, *ymin, *ymax);
    printf("[DEBUG] Vértices del polígono %d:\n", poligono_idx);
}

bool punto_sobre_segmento(Punto p, Punto a, Punto b) {
    double cross = (p.y - a.y) * (b.x - a.x) - (p.x - a.x) * (b.y - a.y);
    if (fabs(cross) > 1e-10) return false;
    
    double dot = (p.x - a.x) * (b.x - a.x) + (p.y - a.y) * (b.y - a.y);
    double len_sq = (b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y);
    
    return dot >= 0 && dot <= len_sq;
}

bool punto_en_poligono(Punto p, int poligono_idx) {
    if (poligono_idx < 0 || poligono_idx >= num_poligonos) {
        return false;
    }
    
    Lista *poly = &poligonos[poligono_idx];
    int n = poly->tamano;
    
    // Ahora recupera devuelve Puntos directamente
    for (int i = 0; i < n; i++) {
        Punto v1 = recupera(i, poly);
        Punto v2 = recupera((i + 1) % n, poly);
        
        if (punto_sobre_segmento(p, v1, v2)) {
            return true;
        }
    }
    
    int cruces = 0;
    for (int i = 0; i < n; i++) {
        Punto a = recupera(i, poly);
        Punto b = recupera((i + 1) % n, poly);
        
        if (a.y > b.y) {
            Punto temp = a;
            a = b;
            b = temp;
        }
        
        if (a.y == b.y) continue;
        if (p.y < a.y || p.y >= b.y) continue;
        
        double x_inter = a.x + (p.y - a.y) * (b.x - a.x) / (b.y - a.y);
        if (x_inter > p.x) {
            cruces++;
        }
    }
    
    return (cruces % 2 == 1);
}

int get_num_puntos(void) {
    return num_puntos;
}

// Funciones de utilidad para visualización de polígonos
int get_num_poligonos(void) {
    return num_poligonos;
}

void imprime_poligono(int poligono_idx) {
    if (poligono_idx < 0 || poligono_idx >= num_poligonos) {
        printf("Error: índice de polígono inválido (%d). Hay %d polígonos.\n", 
               poligono_idx, num_poligonos);
        return;
    }
    
    char nombre[100];
    snprintf(nombre, sizeof(nombre), "Polígono %d", poligono_idx);
    imprime_lista(&poligonos[poligono_idx], nombre);
}

void imprime_todos_poligonos(void) {
    printf("\n╔════════════════════════════════════════╗\n");
    printf("║  LISTADO COMPLETO DE POLÍGONOS        ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("Total de polígonos: %d\n", num_poligonos);
    
    if (num_poligonos == 0) {
        printf("No hay polígonos registrados.\n");
        return;
    }
    
    for (int i = 0; i < num_poligonos; i++) {
        imprime_poligono(i);
    }
}

void imprime_resumen_poligonos(void) {
    printf("\n╔════════════════════════════════════════╗\n");
    printf("║  RESUMEN DE POLÍGONOS                 ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("Total de polígonos: %d\n", num_poligonos);
    printf("Total de puntos: %d\n\n", num_puntos);
    
    if (num_poligonos == 0) {
        printf("No hay polígonos registrados.\n");
        return;
    }
    
    printf("┌─────────┬──────────┬──────────────────────────────────────────────────┐\n");
    printf("│ Polígono│ Vértices │ Bounding Box (xmin, xmax, ymin, ymax)           │\n");
    printf("├─────────┼──────────┼──────────────────────────────────────────────────┤\n");
    
    for (int i = 0; i < num_poligonos; i++) {
        double xmin, ymin, xmax, ymax;
        calcular_bounding_box(i, &xmin, &ymin, &xmax, &ymax);
        
        // Suprimir el debug output temporalmente
        printf("│ %7d │ %8d │ (%.2f, %.2f, %.2f, %.2f) │\n", 
               i, poligonos[i].tamano, xmin, xmax, ymin, ymax);
    }
    
    printf("└─────────┴──────────┴──────────────────────────────────────────────────┘\n\n");
}
