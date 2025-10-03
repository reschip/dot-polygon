# Programa de Verificación de Puntos en Polígonos

Este programa en C verifica si puntos geográficos están dentro de polígonos utilizando estructuras de datos optimizadas (cursor) y el algoritmo de raycasting. Diseñado para procesar grandes volúmenes de datos geoespaciales.

## Características Principales

- ✅ **Rendimiento**: Maneja hasta 250,000 puntos y 1,000 polígonos
- ✅ **Flexibilidad**: Soporta polígonos de N vértices (hasta 5,000 por polígono)
- ✅ **Optimización**: Filtro rápido con Bounding Box antes del raycasting
- ✅ **Estructura de Cursor**: Gestión eficiente de memoria sin punteros tradicionales
- ✅ **Visualización**: Incluye visualizador interactivo con Plotly (Python)

## Estructura del Proyecto

### Archivos de Código

#### Módulo Cursor (`cursor.h` / `cursor.c`)
- **Propósito**: Implementa la estructura de cursor para manejar listas sin usar punteros tradicionales
- **Funciones principales**:
  - `inicializa_cursor()`: Inicializa el array de cursor
  - `inicializa_lista()`: Crea una nueva lista vacía
  - `inserta_final()`: Inserta un elemento al final de la lista
  - `recupera()`: Obtiene un elemento por posición
  - `busca()`: Busca un elemento en la lista
  - `borra()`: Elimina un elemento de la lista

#### Módulo Geometría (`geometria.h` / `geometria.c`)
- **Propósito**: Contiene algoritmos geométricos y estructuras de datos para puntos y polígonos
- **Constantes**:
  - `MAX_VERTICES_POLIGONO`: 5,000 vértices por polígono
- **Estructuras**:
  - `Punto`: Estructura para coordenadas 2D (x, y)
- **Funciones principales**:
  - `agregar_punto(x, y)`: Añade un punto al array global, retorna su índice
  - `agregar_poligono(vertices[], n)`: Añade un polígono de N vértices
  - `calcular_bounding_box(idx, ...)`: Calcula el rectángulo envolvente de un polígono
  - `punto_sobre_segmento(p, a, b)`: Verifica si un punto está sobre un segmento
  - `punto_en_poligono(p, idx)`: Algoritmo principal de raycasting con detección de bordes

#### Módulo Archivos (`archivos.h` / `archivos.c`)
- **Propósito**: Maneja la entrada y salida de archivos
- **Funciones principales**:
  - `leer_puntos_archivo()`: Lee puntos desde el primer archivo
  - `leer_poligonos_archivo()`: Lee polígonos desde el segundo archivo
  - `procesar_puntos_prueba()`: Procesa puntos de prueba y genera resultados

#### Programa Principal (`main.c`)
- **Propósito**: Orquesta la ejecución del programa
- **Flujo**:
  1. Valida argumentos de línea de comandos
  2. Inicializa el cursor
  3. Lee puntos del primer archivo
  4. Lee polígonos del segundo archivo
  5. Procesa puntos de prueba del tercer archivo
  6. Muestra resultados

### Archivos de Datos

- `puntos.txt`: Lista de puntos con coordenadas x y (una por línea, formato: `x y`)
- `poligonos.txt`: Lista de polígonos definidos por índices de puntos (un índice por línea, separados por líneas vacías)
- `prueba.txt`: Puntos de prueba para verificar (formato: `x y`)
- `resultados.txt`: Archivo de salida generado con los resultados del análisis


## Uso

```bash
./poligonos <archivo_puntos> <archivo_poligonos> <archivo_prueba>
```

### Ejemplo
```bash
./poligonos puntos.txt poligonos.txt prueba.txt
```

## Formato de Archivos

### Archivo de Puntos (`puntos.txt`)
Coordenadas de vértices, una por línea:
```
-96.8999 19.0959
-96.8997 19.0959
-96.8994 19.0958
-96.8991 19.0957
...
```

### Archivo de Polígonos (`poligonos.txt`)
Índices de vértices que forman cada polígono, un índice por línea, polígonos separados por línea vacía:
```
0
1
2
3

4
5
6
7
8

...
```
**Nota**: Cada polígono puede tener diferente número de vértices (mínimo 3, máximo 5,000)

### Archivo de Prueba (`prueba.txt`)
Puntos a verificar, una coordenada por línea:
```
-96.452318 18.734562
-96.123456 19.567890
```

## Algoritmo

### Fase 1: Filtro Rápido (Bounding Box)
Para cada polígono, calcula su rectángulo envolvente (xmin, xmax, ymin, ymax). Si el punto de prueba está fuera de este rectángulo, se descarta inmediatamente sin hacer cálculos costosos.

### Fase 2: Detección de Bordes
Verifica si el punto está exactamente sobre alguno de los bordes del polígono usando el producto cruz. Si está sobre un borde, se considera "dentro".

### Fase 3: Raycasting
Para puntos que no están en bordes:
1. Lanza un rayo horizontal hacia la derecha desde el punto
2. Cuenta cuántas veces el rayo cruza las aristas del polígono
3. Si el número de cruces es **impar**, el punto está **dentro**
4. Si el número de cruces es **par**, el punto está **fuera**

## Características Técnicas

- **Estructura de cursor**: Evita el uso de punteros tradicionales (arrays indexados)
- **Optimización de memoria**: Arrays globales con límites definidos en tiempo de compilación
- **Validación de entrada**: Verificación estricta de límites y rangos
- **Manejo de errores**: Validación de archivos, índices y datos geométricos
- **Modularidad**: Código organizado en módulos independientes
- **Depuración**: Sistema de debug opcional con información de bounding boxes

## Límites del Sistema

### Definidos en `cursor.h`:
- **MAX_PUNTOS**: 250,000 vértices totales
- **MAX_POLIGONOS**: 1,000 polígonos
- **N (Cursor)**: 500,000 nodos

### Definidos en `geometria.h`:
- **MAX_VERTICES_POLIGONO**: 5,000 vértices por polígono individual

### Requisitos:
- Cada polígono debe tener mínimo 3 vértices
- Los índices de vértices deben ser válidos (0 ≤ índice < num_puntos)

## Dependencias

- **Compilador GCC** (compatible con C99 o superior)
- **Biblioteca matemática** (libm) - para funciones como `fabs()`
- **Sistema operativo Linux/Unix** (o compatible)
