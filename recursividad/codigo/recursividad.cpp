// =============================================================
//  Tema 1: RECURSIVIDAD en C++
//  Autor : Suarez Churata Midwar Anthony  (Cod. 255870)
//  Compilar: g++ recursividad.cpp -o recursividad
// =============================================================
#include <iostream>
#include <string>
using namespace std;

// 1) Factorial:  n! = n * (n-1)!      caso base: 0! = 1
long long factorial(int n) {
    if (n <= 1) return 1;              // caso base
    return n * factorial(n - 1);       // llamada recursiva
}

// 2) Fibonacci:  F(n) = F(n-1) + F(n-2)   casos base: F(0)=0, F(1)=1
long long fibonacci(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// 3) Potencia:  b^e = b * b^(e-1)     caso base: b^0 = 1
double potencia(double b, int e) {
    if (e == 0) return 1;
    return b * potencia(b, e - 1);
}

// 4) Suma de digitos: 1234 -> 4 + suma(123)
int sumaDigitos(int n) {
    if (n < 10) return n;
    return (n % 10) + sumaDigitos(n / 10);
}

// 5) Invertir una cadena: "hola" -> "aloh"
string invertir(const string& s) {
    if (s.size() <= 1) return s;
    return invertir(s.substr(1)) + s[0];
}

// 6) Busqueda binaria recursiva en un arreglo ordenado
int busquedaBinaria(const int a[], int izq, int der, int x) {
    if (izq > der) return -1;                       // no encontrado
    int medio = (izq + der) / 2;
    if (a[medio] == x) return medio;                // encontrado
    if (x < a[medio]) return busquedaBinaria(a, izq, medio - 1, x);
    return busquedaBinaria(a, medio + 1, der, x);
}

// 7) Torres de Hanoi: mover n discos de 'origen' a 'destino'
int movimientos = 0;
void hanoi(int n, char origen, char auxiliar, char destino) {
    if (n == 0) return;
    hanoi(n - 1, origen, destino, auxiliar);
    movimientos++;
    cout << "  Mover disco " << n << " de " << origen << " a " << destino << "\n";
    hanoi(n - 1, auxiliar, origen, destino);
}

// Traza: muestra como se apilan y resuelven las llamadas
long long factorialTraza(int n, int nivel = 0) {
    string sangria(nivel * 2, ' ');
    cout << sangria << "-> factorial(" << n << ")\n";
    long long r = (n <= 1) ? 1 : n * factorialTraza(n - 1, nivel + 1);
    cout << sangria << "<- factorial(" << n << ") = " << r << "\n";
    return r;
}

int main() {
    int op;
    do {
        cout << "\n===== RECURSIVIDAD EN C++ =====\n"
             << "1. Factorial\n2. Fibonacci\n3. Potencia\n4. Suma de digitos\n"
             << "5. Invertir cadena\n6. Busqueda binaria\n7. Torres de Hanoi\n"
             << "8. Traza del factorial (pila de llamadas)\n0. Salir\n"
             << "Opcion: ";
        cin >> op;
        switch (op) {
        case 1: { int n; cout << "n = "; cin >> n;
                  cout << n << "! = " << factorial(n) << "\n"; break; }
        case 2: { int n; cout << "Cuantos terminos? "; cin >> n;
                  for (int i = 0; i < n; i++) cout << fibonacci(i) << " ";
                  cout << "\n"; break; }
        case 3: { double b; int e; cout << "Base = "; cin >> b;
                  cout << "Exponente = "; cin >> e;
                  cout << b << "^" << e << " = " << potencia(b, e) << "\n"; break; }
        case 4: { int n; cout << "Numero = "; cin >> n;
                  cout << "Suma de digitos = " << sumaDigitos(n) << "\n"; break; }
        case 5: { string s; cout << "Palabra = "; cin >> s;
                  cout << "Invertida = " << invertir(s) << "\n"; break; }
        case 6: { int a[] = {3, 8, 12, 17, 23, 31, 42, 56, 64, 77};
                  int n = 10, x;
                  cout << "Arreglo: "; for (int v : a) cout << v << " ";
                  cout << "\nBuscar = "; cin >> x;
                  int p = busquedaBinaria(a, 0, n - 1, x);
                  if (p == -1) cout << "No encontrado\n";
                  else cout << "Encontrado en la posicion " << p << "\n";
                  break; }
        case 7: { int n; cout << "Numero de discos = "; cin >> n;
                  movimientos = 0; hanoi(n, 'A', 'B', 'C');
                  cout << "Total de movimientos: " << movimientos
                       << "  (2^n - 1)\n"; break; }
        case 8: { int n; cout << "n = "; cin >> n; factorialTraza(n); break; }
        case 0: cout << "Fin del programa.\n"; break;
        default: cout << "Opcion no valida\n";
        }
    } while (op != 0);
    return 0;
}
