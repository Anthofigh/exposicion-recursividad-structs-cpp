# Exposición del curso: Recursividad y Structs en C++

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
Es un programa con menú que incluye factorial, Fibonacci, potencia, suma de dígitos, invertir una cadena, búsqueda binaria, Torres de Hanoi y una traza que muestra la pila de llamadas.

### 2. Structs
La aplicación es un registro de notas de estudiantes que usa un struct anidado (`Fecha`), un arreglo dentro del struct, un arreglo de structs, paso por referencia y `const &`. Permite registrar, mostrar, buscar, ordenar por promedio, sacar estadísticas y ver el `sizeof`.
