#ifndef GEOMETRIA_H
#define GEOMETRIA_H

#include <stdbool.h>
#include "cursor.h"

typedef struct {
    double x;
    double y;
} Punto;

#define MAX_VERTICES_POLIGONO 5000

// Variables globales para puntos y polígonos
extern Punto puntos[MAX_PUNTOS];
extern int num_puntos;
extern int poligonos[MAX_POLIGONOS][MAX_VERTICES_POLIGONO]; 
extern int num_vertices_poligono[MAX_POLIGONOS]; 
extern int num_poligonos;

int agregar_punto(double x, double y);
int agregar_poligono(int* vertices, int num_vertices);
void calcular_bounding_box(int poligono_idx, double *xmin, double *ymin, double *xmax, double *ymax);
bool punto_sobre_segmento(Punto p, Punto a, Punto b);
bool punto_en_poligono(Punto p, int poligono_idx);

#endif 
