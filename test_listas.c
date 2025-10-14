#include <stdio.h>
#include "cursor.h"
#include "geometria.h"

int main() {
    // Inicializar el cursor
    inicializa_cursor();
    
    printf("╔═══════════════════════════════════════════════════╗\n");
    printf("║  TEST DE FUNCIONES DE VISUALIZACIÓN DE LISTAS    ║\n");
    printf("╚═══════════════════════════════════════════════════╝\n\n");
    
    // Crear algunos puntos
    printf("1. Creando puntos...\n");
    int p1 = agregar_punto(-96.5, 18.7);
    int p2 = agregar_punto(-96.6, 18.8);
    int p3 = agregar_punto(-96.4, 18.9);
    int p4 = agregar_punto(-96.3, 18.6);
    int p5 = agregar_punto(-96.7, 18.5);
    int p6 = agregar_punto(-96.8, 18.4);
    
    printf("   ✓ Creados %d puntos\n\n", get_num_puntos());
    
    // Crear algunos polígonos
    printf("2. Creando polígonos...\n");
    
    // Triángulo
    int triangulo[] = {p1, p2, p3};
    int poly1 = agregar_poligono(triangulo, 3);
    printf("   ✓ Polígono %d: Triángulo con 3 vértices\n", poly1);
    
    // Cuadrilátero
    int cuadrilatero[] = {p4, p5, p6, p1};
    int poly2 = agregar_poligono(cuadrilatero, 4);
    printf("   ✓ Polígono %d: Cuadrilátero con 4 vértices\n", poly2);
    
    // Pentágono
    int pentagono[] = {p1, p2, p3, p4, p5};
    int poly3 = agregar_poligono(pentagono, 5);
    printf("   ✓ Polígono %d: Pentágono con 5 vértices\n\n", poly3);
    
    // Mostrar número de polígonos
    printf("3. Información general:\n");
    printf("   • Total de polígonos creados: %d\n", get_num_poligonos());
    printf("   • Total de puntos: %d\n\n", get_num_puntos());
    
    // Imprimir un polígono específico
    printf("4. Detalles del Polígono 0 (seleccionado):\n");
    imprime_poligono(0);
    
    // Imprimir resumen de todos
    printf("5. Resumen de todos los polígonos:\n");
    imprime_resumen_poligonos();
    
    // Verificar tamaño y si está vacía
    printf("6. Verificaciones adicionales:\n");
    printf("   • Tamaño del polígono 0: %d vértices\n", tamano_lista(&poligonos[0]));
    printf("   • Tamaño del polígono 1: %d vértices\n", tamano_lista(&poligonos[1]));
    printf("   • Tamaño del polígono 2: %d vértices\n", tamano_lista(&poligonos[2]));
    printf("   • ¿Polígono 0 está vacío?: %s\n", esta_vacia(&poligonos[0]) ? "Sí" : "No");
    printf("   • ¿Polígono 3 existe?: %s\n\n", get_num_poligonos() > 3 ? "Sí" : "No");
    
    // Opción: Imprimir TODOS los polígonos con detalle
    char respuesta;
    printf("¿Desea ver el listado completo de todos los polígonos? (s/n): ");
    scanf(" %c", &respuesta);
    
    if (respuesta == 's' || respuesta == 'S') {
        imprime_todos_poligonos();
    }
    
    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║  FIN DEL TEST                                     ║\n");
    printf("╚═══════════════════════════════════════════════════╝\n");
    
    return 0;
}

