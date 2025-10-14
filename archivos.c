#include <stdio.h>
#include <stdlib.h>
#include "archivos.h"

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

int leer_poligonos_archivo(const char* nombre_archivo) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombre_archivo);
        return -1;
    }
    
    int poligonos_leidos = 0;
    int vertices[N];
    int n = 0;
    char linea[10000];
    int linea_actual = 0;
    
    while (fgets(linea, sizeof(linea), archivo)) {
        linea_actual++;
        char *ptr = linea;
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        
        if (*ptr == '\n' || *ptr == '\0') {
            if (n >= 3) {
                if (agregar_poligono(vertices, n) == -1) {
                    fclose(archivo);
                    return -1;
                }
                poligonos_leidos++;
            } else if (n > 0 && n < 3) {
                printf("Advertencia: polígono con menos de 3 vértices antes de la línea %d ignorado\n", linea_actual);
            }
            n = 0;
            continue;
        }
        
        int idx;
        if (sscanf(ptr, "%d", &idx) == 1) {
            if (n < N) {
                vertices[n++] = idx;
            } else {
                printf("Advertencia: polígono con demasiados vértices en línea %d\n", linea_actual);
            }
        }
    }
    
    if (n >= 3) {
        if (agregar_poligono(vertices, n) == -1) {
            fclose(archivo);
            return -1;
        }
        poligonos_leidos++;
    } else if (n > 0 && n < 3) {
        printf("Advertencia: polígono con menos de 3 vértices al final del archivo ignorado\n");
    }
    
    fclose(archivo);
    printf("Se leyeron %d polígonos del archivo %s\n", poligonos_leidos, nombre_archivo);
    return poligonos_leidos;
}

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
        
        for (int i = 0; i < num_poligonos; i++) {
            double xmin, ymin, xmax, ymax;
            calcular_bounding_box(i, &xmin, &ymin, &xmax, &ymax);
            
            if (x >= xmin && x <= xmax && y >= ymin && y <= ymax) {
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
