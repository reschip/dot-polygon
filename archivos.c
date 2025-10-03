#include <stdio.h>
#include <stdlib.h>
#include "archivos.h"

// Función para leer puntos del primer archivo
int leer_puntos_archivo(const char* nombre_archivo) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombre_archivo);
        return -1;
    }
    
    double x, y;
    int puntos_leidos = 0;
    
    while (fscanf(archivo, "%lf %lf", &x, &y) == 2) {
        if (agregar_punto(x, y) == -1) {
            break;
        }
        puntos_leidos++;
    }
    
    fclose(archivo);
    printf("Se leyeron %d puntos del archivo %s\n", puntos_leidos, nombre_archivo);
    return puntos_leidos;
}

// Función para leer polígonos del segundo archivo (formato: un vértice por línea, polígonos separados por línea en blanco)
int leer_poligonos_archivo(const char* nombre_archivo) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombre_archivo);
        return -1;
    }
    int poligonos_leidos = 0;
    int vertices[MAX_VERTICES_POLIGONO];
    int n = 0;
    char linea[10000];
    int linea_actual = 0;
    while (fgets(linea, sizeof(linea), archivo)) {
        linea_actual++;
        // Quitar espacios y saltos de línea
        char *ptr = linea;
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        if (*ptr == '\n' || *ptr == '\0') {
            // Línea en blanco: fin de polígono
            if (n >= 3 && n <= MAX_VERTICES_POLIGONO) {
                if (agregar_poligono(vertices, n) == -1) {
                    fclose(archivo);
                    return -1;
                }
                poligonos_leidos++;
            } else if (n > MAX_VERTICES_POLIGONO) {
                printf("Advertencia: polígono con %d vértices (límite %d) ignorado antes de la línea %d\n", n, MAX_VERTICES_POLIGONO, linea_actual);
                // No error, solo ignorar
            } else if (n > 0 && n < 3) {
                printf("Advertencia: polígono con menos de 3 vértices antes de la línea %d ignorado\n", linea_actual);
                // No error, solo ignorar
            }
            n = 0;
            continue;
        }
        int idx;
        if (sscanf(ptr, "%d", &idx) == 1) {
            vertices[n++] = idx;
        }
    }
    // Si el archivo no termina con línea en blanco, procesar el último polígono
    if (n >= 3 && n <= MAX_VERTICES_POLIGONO) {
        if (agregar_poligono(vertices, n) == -1) {
            fclose(archivo);
            return -1;
        }
        poligonos_leidos++;
    } else if (n > MAX_VERTICES_POLIGONO) {
        printf("Advertencia: polígono con %d vértices (límite %d) ignorado al final del archivo\n", n, MAX_VERTICES_POLIGONO);
    } else if (n > 0 && n < 3) {
        printf("Advertencia: polígono con menos de 3 vértices al final del archivo ignorado\n");
    }
    fclose(archivo);
    printf("Se leyeron %d polígonos del archivo %s\n", poligonos_leidos, nombre_archivo);
    return poligonos_leidos;
}

// Función para procesar puntos de prueba del tercer archivo (simplificada)
void procesar_puntos_prueba(const char* nombre_archivo) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombre_archivo);
        return;
    }
    
    FILE *resultados = fopen("resultados.txt", "w");
    if (resultados == NULL) {
        printf("Error: no se pudo crear el archivo de resultados\n");
        fclose(archivo);
        return;
    }
    
    double x, y;
    int puntos_procesados = 0;
    
    printf("\n=== RESULTADOS ===\n");
    fprintf(resultados, "=== RESULTADOS ===\n");
    
    while (fscanf(archivo, "%lf %lf", &x, &y) == 2) {
        Punto punto_prueba = {x, y};
        puntos_procesados++;
        
        printf("Punto (%.2f, %.2f):\n", x, y);
        fprintf(resultados, "Punto (%.2f, %.2f):\n", x, y);
        
        bool encontrado = false;
        
        // Recorrer todos los polígonos
        for (int i = 0; i < num_poligonos; i++) {
            // Filtro rápido: Bounding Box
            double xmin, ymin, xmax, ymax;
            calcular_bounding_box(i, &xmin, &ymin, &xmax, &ymax);
            
            if (x >= xmin && x <= xmax && y >= ymin && y <= ymax) {
                // Punto está dentro del bounding box, aplicar raycasting
                if (punto_en_poligono(punto_prueba, i)) {
                    printf("  - DENTRO del polígono %d\n", i);
                    fprintf(resultados, "  - DENTRO del polígono %d\n", i);
                    encontrado = true;
                }
            }
        }
        
        if (!encontrado) {
            printf("  - FUERA de todos los polígonos\n");
            fprintf(resultados, "  - FUERA de todos los polígonos\n");
        }
        
        printf("\n");
        fprintf(resultados, "\n");
    }
    
    fclose(archivo);
    fclose(resultados);
    printf("Se procesaron %d puntos de prueba\n", puntos_procesados);
    printf("Resultados guardados en resultados.txt\n");
}

