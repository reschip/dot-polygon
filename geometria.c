#include <stdio.h>
#include <math.h>
#include "geometria.h"

#define MAX_VERTICES_POLIGONO 5000

Punto puntos[MAX_PUNTOS];
int num_puntos = 0;
int poligonos[MAX_POLIGONOS][MAX_VERTICES_POLIGONO];
int num_vertices_poligono[MAX_POLIGONOS];
int num_poligonos = 0;

int agregar_punto(double x, double y) {
    if (num_puntos >= MAX_PUNTOS) {
        printf("Error: demasiados puntos (máximo %d)\n", MAX_PUNTOS);
        return -1;
    }
    
    puntos[num_puntos].x = x;
    puntos[num_puntos].y = y;
    return num_puntos++;
}

enum { POLIGONO_OK = 0, POLIGONO_ERROR = -1 };
int agregar_poligono(int* vertices, int n) {
    if (num_poligonos >= MAX_POLIGONOS) {
        printf("Error: demasiados polígonos (máximo %d)\n", MAX_POLIGONOS);
        return POLIGONO_ERROR;
    }
    if (n < 3 || n > MAX_VERTICES_POLIGONO) {
        printf("Error: número de vértices inválido (%d)\n", n);
        return POLIGONO_ERROR;
    }
    for (int i = 0; i < n; i++) {
        poligonos[num_poligonos][i] = vertices[i];
    }
    num_vertices_poligono[num_poligonos] = n;
    return num_poligonos++;
}

void calcular_bounding_box(int poligono_idx, double *xmin, double *ymin, double *xmax, double *ymax) {
    if (poligono_idx < 0 || poligono_idx >= num_poligonos) {
        *xmin = *xmax = *ymin = *ymax = 0.0;
        return;
    }
    int n = num_vertices_poligono[poligono_idx];
    if (n < 1) {
        *xmin = *xmax = *ymin = *ymax = 0.0;
        return;
    }
    int v = poligonos[poligono_idx][0];
    *xmin = *xmax = puntos[v].x;
    *ymin = *ymax = puntos[v].y;
    for (int i = 1; i < n; i++) {
        v = poligonos[poligono_idx][i];
        double x = puntos[v].x;
        double y = puntos[v].y;
        if (x < *xmin) *xmin = x;
        if (x > *xmax) *xmax = x;
        if (y < *ymin) *ymin = y;
        if (y > *ymax) *ymax = y;
    }
    printf("[DEBUG] Polígono %d: Bounding box: xmin=%.6f, xmax=%.6f, ymin=%.6f, ymax=%.6f\n", poligono_idx, *xmin, *xmax, *ymin, *ymax);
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
    int n = num_vertices_poligono[poligono_idx];
    
    for (int i = 0; i < n; i++) {
        int v1 = poligonos[poligono_idx][i];
        int v2 = poligonos[poligono_idx][(i + 1) % n];
        
        if (v1 < 0 || v1 >= num_puntos || v2 < 0 || v2 >= num_puntos) {
            continue;
        }
        
        if (punto_sobre_segmento(p, puntos[v1], puntos[v2])) {
            return true;
        }
    }
    
    int cruces = 0;
    for (int i = 0; i < n; i++) {
        int v1 = poligonos[poligono_idx][i];
        int v2 = poligonos[poligono_idx][(i + 1) % n];
        
        if (v1 < 0 || v1 >= num_puntos || v2 < 0 || v2 >= num_puntos) {
            continue;
        }
        
        Punto a = puntos[v1];
        Punto b = puntos[v2];
        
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
