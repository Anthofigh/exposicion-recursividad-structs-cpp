// =============================================================
//  Tema 1: RECURSIVIDAD en C++
//  Aplicacion: Gestion de registros ganaderos
//  Autor : Suarez Churata Midwar Anthony  (Cod. 255870)
//  Compilar: g++ recursividad.cpp -o recursividad
// =============================================================
#include <iostream>
#include <string>
using namespace std;

const int N = 6;

// Registros del hato (arreglos paralelos, ordenados por arete)
int    aretes[N] = {101, 104, 108, 112, 115, 120};
string nombres[N] = {"Pinta", "Negra", "Lucero", "Manchada", "Torito", "Estrella"};
double pesos[N]  = {420.5, 385.0, 510.2, 398.7, 450.0, 362.3};   // kg

// 1) Mostrar el registro de forma recursiva
void mostrar(int i) {
    if (i == N) return;                                  // caso base
    cout << "  Arete " << aretes[i] << "  " << nombres[i]
         << "  " << pesos[i] << " kg\n";
    mostrar(i + 1);                                      // llamada recursiva
}

// 2) Suma recursiva de pesos:  suma(i) = pesos[i] + suma(i+1)
double sumaPesos(int i) {
    if (i == N) return 0;                                // caso base
    return pesos[i] + sumaPesos(i + 1);
}

// 3) Animal mas pesado (maximo recursivo)
int masPesado(int i) {
    if (i == N - 1) return i;                            // caso base: ultimo
    int resto = masPesado(i + 1);
    return (pesos[i] > pesos[resto]) ? i : resto;
}

// 4) Contar animales que superan un peso minimo
int contarAptos(int i, double minimo) {
    if (i == N) return 0;
    return (pesos[i] >= minimo ? 1 : 0) + contarAptos(i + 1, minimo);
}

// 5) Busqueda binaria recursiva por numero de arete
int buscarArete(int izq, int der, int arete) {
    if (izq > der) return -1;                            // no existe
    int medio = (izq + der) / 2;
    if (aretes[medio] == arete) return medio;            // encontrado
    if (arete < aretes[medio]) return buscarArete(izq, medio - 1, arete);
    return buscarArete(medio + 1, der, arete);
}

// 6) Proyeccion del hato: P(n) = P(n-1) * (1 + tasa)
double proyeccion(double inicial, double tasa, int anios) {
    if (anios == 0) return inicial;                      // caso base
    return proyeccion(inicial, tasa, anios - 1) * (1 + tasa);
}

// 7) Traza: muestra la pila de llamadas de la suma de pesos
double sumaTraza(int i, int nivel = 0) {
    string sangria(nivel * 2, ' ');
    cout << sangria << "-> sumaPesos(" << i << ")\n";
    double r = (i == N) ? 0 : pesos[i] + sumaTraza(i + 1, nivel + 1);
    cout << sangria << "<- sumaPesos(" << i << ") = " << r << "\n";
    return r;
}

int main() {
    int op;
    do {
        cout << "\n===== REGISTRO GANADERO (RECURSIVIDAD) =====\n"
             << "1. Mostrar registro\n2. Peso total y promedio\n"
             << "3. Animal mas pesado\n4. Animales aptos para venta\n"
             << "5. Buscar por arete\n6. Proyeccion del hato\n"
             << "7. Traza de la recursion\n0. Salir\nOpcion: ";
        cin >> op;
        switch (op) {
        case 1: mostrar(0); break;
        case 2: { double t = sumaPesos(0);
                  cout << "Peso total: " << t << " kg   Promedio: "
                       << t / N << " kg\n"; break; }
        case 3: { int p = masPesado(0);
                  cout << "Mas pesado: " << nombres[p] << " (arete "
                       << aretes[p] << ") con " << pesos[p] << " kg\n"; break; }
        case 4: { double m; cout << "Peso minimo para venta (kg): "; cin >> m;
                  cout << "Animales aptos: " << contarAptos(0, m) << "\n"; break; }
        case 5: { int a; cout << "Numero de arete: "; cin >> a;
                  int p = buscarArete(0, N - 1, a);
                  if (p == -1) cout << "No existe ese arete\n";
                  else cout << "Encontrado: " << nombres[p] << ", "
                            << pesos[p] << " kg\n"; break; }
        case 6: { double ini, tasa; int an;
                  cout << "Cabezas actuales: "; cin >> ini;
                  cout << "Tasa de crecimiento anual (ej. 0.15): "; cin >> tasa;
                  cout << "Anios: "; cin >> an;
                  cout << "Cabezas estimadas: " << (int)proyeccion(ini, tasa, an)
                       << "\n"; break; }
        case 7: sumaTraza(0); break;
        case 0: cout << "Fin del programa.\n"; break;
        default: cout << "Opcion no valida\n";
        }
    } while (op != 0);
    return 0;
}
