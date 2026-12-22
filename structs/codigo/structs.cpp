// =============================================================
//  Tema 2: STRUCTS (estructuras) en C++
//  Aplicacion: Gestion de registros ganaderos
//  Autor : Suarez Churata Midwar Anthony  (Cod. 255870)
//  Compilar: g++ structs.cpp -o structs
// =============================================================
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 100;

// Struct anidado: fecha
struct Fecha {
    int dia, mes, anio;
};

// Struct principal: un animal del hato
struct Animal {
    int    arete;          // numero de identificacion
    string nombre;
    string raza;
    char   sexo;           // 'M' macho, 'H' hembra
    Fecha  nacimiento;     // struct dentro de struct
    double pesos[3];       // pesajes trimestrales (kg)
    bool   vacunado;
};

// Peso actual = ultimo pesaje
double pesoActual(const Animal& a) {
    return a.pesos[2];
}

// Ganancia de peso entre el primer y el ultimo pesaje
double ganancia(const Animal& a) {
    return a.pesos[2] - a.pesos[0];
}

// Paso por referencia: llena los datos del animal
void registrarAnimal(Animal& a) {
    cout << "  Arete    : "; cin >> a.arete;
    cin.ignore();
    cout << "  Nombre   : "; getline(cin, a.nombre);
    cout << "  Raza     : "; getline(cin, a.raza);
    cout << "  Sexo (M/H): "; cin >> a.sexo;
    cout << "  Nacimiento (dd mm aaaa): ";
    cin >> a.nacimiento.dia >> a.nacimiento.mes >> a.nacimiento.anio;
    for (int i = 0; i < 3; i++) {
        cout << "  Pesaje " << i + 1 << " (kg): ";
        cin >> a.pesos[i];
    }
    char v; cout << "  Vacunado (s/n): "; cin >> v;
    a.vacunado = (v == 's' || v == 'S');
}

// Paso por referencia constante: solo lectura
void mostrarAnimal(const Animal& a) {
    cout << left << setw(7) << a.arete << setw(11) << a.nombre
         << setw(13) << a.raza << setw(4) << a.sexo
         << right << setfill('0') << setw(2) << a.nacimiento.dia << "/"
         << setw(2) << a.nacimiento.mes << "/" << a.nacimiento.anio
         << setfill(' ') << fixed << setprecision(1)
         << setw(9) << pesoActual(a) << setw(9) << ganancia(a)
         << (a.vacunado ? "   Si" : "   No") << "\n";
    cout.unsetf(ios::fixed);
}

void mostrarHato(const Animal hato[], int n) {
    if (n == 0) { cout << "No hay animales registrados.\n"; return; }
    cout << "\n" << left << setw(7) << "ARETE" << setw(11) << "NOMBRE"
         << setw(13) << "RAZA" << setw(4) << "S" << "NACIMIENTO"
         << "  PESO(kg) GANANCIA VACUNA\n" << string(75, '-') << "\n";
    for (int i = 0; i < n; i++) mostrarAnimal(hato[i]);
}

int buscarPorArete(const Animal hato[], int n, int arete) {
    for (int i = 0; i < n; i++)
        if (hato[i].arete == arete) return i;
    return -1;
}

// Ordenar por peso actual (mayor a menor): se intercambian structs completos
void ordenarPorPeso(Animal hato[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (pesoActual(hato[j]) < pesoActual(hato[j + 1])) {
                Animal tmp = hato[j];
                hato[j] = hato[j + 1];
                hato[j + 1] = tmp;
            }
}

// Recursividad (tema 1) aplicada al arreglo de structs
double pesoTotal(const Animal hato[], int n) {
    if (n == 0) return 0;                                   // caso base
    return pesoActual(hato[n - 1]) + pesoTotal(hato, n - 1); // recursivo
}

void reporte(const Animal hato[], int n) {
    if (n == 0) { cout << "No hay datos.\n"; return; }
    int mejor = 0, vacunados = 0, hembras = 0;
    for (int i = 0; i < n; i++) {
        if (ganancia(hato[i]) > ganancia(hato[mejor])) mejor = i;
        if (hato[i].vacunado) vacunados++;
        if (hato[i].sexo == 'H' || hato[i].sexo == 'h') hembras++;
    }
    double total = pesoTotal(hato, n);
    cout << fixed << setprecision(1);
    cout << "Total de cabezas      : " << n << " (" << hembras << " hembras, "
         << n - hembras << " machos)\n";
    cout << "Peso total del hato   : " << total << " kg\n";
    cout << "Peso promedio         : " << total / n << " kg\n";
    cout << "Mayor ganancia de peso: " << hato[mejor].nombre << " (+"
         << ganancia(hato[mejor]) << " kg)\n";
    cout << "Vacunados             : " << vacunados << " de " << n << "\n";
    cout.unsetf(ios::fixed);
}

int main() {
    Animal hato[MAX] = {
        {101, "Pinta",   "Brown Swiss", 'H', {12, 3, 2022}, {380, 401, 420.5}, true},
        {104, "Negra",   "Holstein",    'H', {5, 7, 2022},  {350, 368, 385},   false},
        {108, "Lucero",  "Brahman",     'M', {20, 1, 2021}, {470, 492, 510.2}, true},
        {112, "Manchada","Holstein",    'H', {9, 11, 2022}, {360, 381, 398.7}, true}
    };
    int n = 4;

    int op;
    do {
        cout << "\n===== GESTION DE REGISTROS GANADEROS (STRUCTS) =====\n"
             << "1. Registrar animal\n2. Mostrar hato\n3. Buscar por arete\n"
             << "4. Ordenar por peso\n5. Reporte del hato\n"
             << "6. Tamano en memoria\n0. Salir\nOpcion: ";
        cin >> op;
        switch (op) {
        case 1:
            if (n < MAX) { registrarAnimal(hato[n]); n++;
                           cout << "Animal registrado.\n"; }
            else cout << "Registro lleno.\n";
            break;
        case 2: mostrarHato(hato, n); break;
        case 3: { int a; cout << "Arete a buscar: "; cin >> a;
                  int p = buscarPorArete(hato, n, a);
                  if (p == -1) cout << "No existe ese arete.\n";
                  else mostrarAnimal(hato[p]);
                  break; }
        case 4: ordenarPorPeso(hato, n); mostrarHato(hato, n); break;
        case 5: reporte(hato, n); break;
        case 6: cout << "sizeof(Fecha)  = " << sizeof(Fecha) << " bytes\n"
                     << "sizeof(Animal) = " << sizeof(Animal) << " bytes\n"; break;
        case 0: cout << "Fin del programa.\n"; break;
        default: cout << "Opcion no valida\n";
        }
    } while (op != 0);
    return 0;
}
