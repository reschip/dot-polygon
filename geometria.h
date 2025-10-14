#ifndef GEOMETRIA_H
#define GEOMETRIA_H

#include <stdbool.h>
#include "cursor.h"

#define ESCALA 1000000

extern Lista poligonos[MAX_POLIGONOS];
extern int num_poligonos;
extern int num_puntos;

int agregar_punto(double x, double y);
int agregar_poligono(int* vertices, int num_vertices);
void calcular_bounding_box(int poligono_idx, double *xmin, double *ymin, double *xmax, double *ymax);
bool punto_sobre_segmento(Punto p, Punto a, Punto b);
bool punto_en_poligono(Punto p, int poligono_idx);
int get_num_puntos(void);
Punto get_punto(int idx);

// Funciones de utilidad para visualización de polígonos
int get_num_poligonos(void);
void imprime_poligono(int poligono_idx);
void imprime_todos_poligonos(void);
void imprime_resumen_poligonos(void);

#endif
