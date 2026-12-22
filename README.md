# Exposición del curso: Recursividad y Structs en C++ — Gestión de registros ganaderos

**Estudiante:** Suarez Churata Midwar Anthony, código 255870

| Tema | Video | Código | Presentación (Beamer) |
|------|-------|--------|-----------------------|
| Recursividad | [Video 1](PEGAR_ENLACE_YOUTUBE_1) | `recursividad/codigo/recursividad.cpp` | `recursividad/presentacion/recursividad.tex` |
| Structs | [Video 2](PEGAR_ENLACE_YOUTUBE_2) | `structs/codigo/structs.cpp` | `structs/presentacion/structs.tex` |

## Compilar el código
```bash
g++ recursividad/codigo/recursividad.cpp -o recursividad
./recursividad

g++ structs/codigo/structs.cpp -o structs
./structs
```

## Compilar las presentaciones
```bash
cd recursividad/presentacion && pdflatex recursividad.tex
cd structs/presentacion && pdflatex structs.tex
```
También se pueden subir los `.tex` a Overleaf y compilarlos con pdfLaTeX.

## Contenido

### 1. Recursividad
Funciones recursivas sobre los registros del hato: mostrar, peso total, animal más pesado, animales aptos para venta, búsqueda binaria por arete, proyección del hato y traza de la pila.

### 2. Structs
Gestión de registros ganaderos: struct `Animal` con struct anidado `Fecha`, arreglo de pesajes, arreglo de structs (hato), paso por referencia y `const &`, y recursividad sobre el hato. Permite registrar, mostrar, buscar por arete, ordenar por peso, generar un reporte y ver el `sizeof`.
