#include <stdlib.h>
#include <stdio.h>
#include "cursor.h"
#include "geometria.h"
#include "archivos.h"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Uso: %s <archivo_puntos> <archivo_poligonos> <archivo_prueba>\n", argv[0]);
        printf("Ejemplo: %s puntos.txt poligonos.txt prueba.txt\n", argv[0]);
        return 1;
    }
    
    inicializa_cursor();
    
    
    printf("1. Leyendo puntos del archivo: %s\n", argv[1]);
    int puntos_leidos = leer_puntos_archivo(argv[1]);
    if (puntos_leidos == -1) {
        printf("Error al leer el archivo de puntos\n");
        return 1;
    }
    
    printf("\n2. Leyendo polígonos del archivo: %s\n", argv[2]);
    int poligonos_leidos = leer_poligonos_archivo(argv[2]);
    if (poligonos_leidos == -1) {
        printf("Error al leer el archivo de polígonos\n");
        return 1;
    }
    
    procesar_puntos_prueba(argv[3]);
    
    printf("Total de puntos leídos: %d\n", puntos_leidos);
    printf("Total de polígonos leídos: %d\n", poligonos_leidos);
    printf("Resultados guardados en: resultados.txt\n");
    
    return 0;
}
