// =============================================================
//  Tema 2: STRUCTS (estructuras) en C++
//  Aplicacion: Registro de notas de estudiantes
//  Autor : Suarez Churata Midwar Anthony  (Cod. 255870)
//  Compilar: g++ structs.cpp -o structs
// =============================================================
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 50;
const int NUM_NOTAS = 3;

// Struct anidado: una estructura dentro de otra
struct Fecha {
    int dia, mes, anio;
};

// Struct principal
struct Estudiante {
    string codigo;
    string nombre;
    Fecha  nacimiento;          // campo de tipo struct
    float  notas[NUM_NOTAS];    // arreglo dentro del struct
    float  promedio;
};

// --- Funciones que reciben structs ---

// Paso por referencia: modifica el struct original
void leerEstudiante(Estudiante& e) {
    cout << "  Codigo : ";  cin >> e.codigo;
    cin.ignore();
    cout << "  Nombre : ";  getline(cin, e.nombre);
    cout << "  Fecha de nacimiento (dd mm aaaa): ";
    cin >> e.nacimiento.dia >> e.nacimiento.mes >> e.nacimiento.anio;
    for (int i = 0; i < NUM_NOTAS; i++) {
        do {
            cout << "  Nota " << i + 1 << " (0-20): ";
            cin >> e.notas[i];
        } while (e.notas[i] < 0 || e.notas[i] > 20);
    }
}

void calcularPromedio(Estudiante& e) {
    float suma = 0;
    for (int i = 0; i < NUM_NOTAS; i++) suma += e.notas[i];
    e.promedio = suma / NUM_NOTAS;
}

// Paso por referencia constante: solo lectura, no copia el struct
void mostrarEstudiante(const Estudiante& e) {
    cout << left << setw(10) << e.codigo << setw(25) << e.nombre
         << setfill('0') << right
         << setw(2) << e.nacimiento.dia << "/"
         << setw(2) << e.nacimiento.mes << "/"
         << e.nacimiento.anio << setfill(' ') << "   ";
    for (int i = 0; i < NUM_NOTAS; i++) cout << setw(6) << e.notas[i];
    cout << fixed << setprecision(2) << setw(9) << e.promedio
         << (e.promedio >= 10.5 ? "  APROBADO" : "  DESAPROBADO") << "\n";
    cout.unsetf(ios::fixed);
}

void mostrarTodos(const Estudiante lista[], int n) {
    if (n == 0) { cout << "No hay estudiantes registrados.\n"; return; }
    cout << "\n" << left << setw(10) << "CODIGO" << setw(25) << "NOMBRE"
         << "NACIMIENTO   " << "   N1    N2    N3  PROMEDIO\n";
    cout << string(85, '-') << "\n";
    for (int i = 0; i < n; i++) mostrarEstudiante(lista[i]);
}

int buscarPorCodigo(const Estudiante lista[], int n, const string& cod) {
    for (int i = 0; i < n; i++)
        if (lista[i].codigo == cod) return i;
    return -1;
}

// Ordenar por promedio (descendente) - se intercambian structs completos
void ordenarPorPromedio(Estudiante lista[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (lista[j].promedio < lista[j + 1].promedio) {
                Estudiante tmp = lista[j];   // asignacion de struct completo
                lista[j] = lista[j + 1];
                lista[j + 1] = tmp;
            }
}

void estadisticas(const Estudiante lista[], int n) {
    if (n == 0) { cout << "No hay datos.\n"; return; }
    int mejor = 0, aprobados = 0;
    float sumaGeneral = 0;
    for (int i = 0; i < n; i++) {
        if (lista[i].promedio > lista[mejor].promedio) mejor = i;
        if (lista[i].promedio >= 10.5) aprobados++;
        sumaGeneral += lista[i].promedio;
    }
    cout << fixed << setprecision(2);
    cout << "Promedio del aula : " << sumaGeneral / n << "\n";
    cout << "Mejor estudiante  : " << lista[mejor].nombre
         << " (" << lista[mejor].promedio << ")\n";
    cout << "Aprobados         : " << aprobados << " de " << n << "\n";
    cout.unsetf(ios::fixed);
}

int main() {
    // Inicializacion de structs con llaves (datos de ejemplo)
    Estudiante aula[MAX] = {
        {"255870", "Suarez Churata Midwar", {12, 5, 2006}, {16, 15, 18}, 0},
        {"255871", "Quispe Mamani Rosa",    {3, 9, 2005},  {12, 10, 11}, 0},
        {"255872", "Condori Apaza Luis",    {21, 1, 2006}, {8, 9, 10},   0}
    };
    int n = 3;
    for (int i = 0; i < n; i++) calcularPromedio(aula[i]);

    int op;
    do {
        cout << "\n===== REGISTRO DE ESTUDIANTES (STRUCTS) =====\n"
             << "1. Registrar estudiante\n2. Mostrar todos\n"
             << "3. Buscar por codigo\n4. Ordenar por promedio\n"
             << "5. Estadisticas\n6. Tamano en memoria del struct\n0. Salir\n"
             << "Opcion: ";
        cin >> op;
        switch (op) {
        case 1:
            if (n < MAX) {
                leerEstudiante(aula[n]);
                calcularPromedio(aula[n]);
                n++;
                cout << "Estudiante registrado.\n";
            } else cout << "Registro lleno.\n";
            break;
        case 2: mostrarTodos(aula, n); break;
        case 3: {
            string cod; cout << "Codigo a buscar: "; cin >> cod;
            int p = buscarPorCodigo(aula, n, cod);
            if (p == -1) cout << "No existe ese codigo.\n";
            else mostrarEstudiante(aula[p]);
            break; }
        case 4: ordenarPorPromedio(aula, n); mostrarTodos(aula, n); break;
        case 5: estadisticas(aula, n); break;
        case 6:
            cout << "sizeof(Fecha)      = " << sizeof(Fecha) << " bytes\n"
                 << "sizeof(Estudiante) = " << sizeof(Estudiante) << " bytes\n";
            break;
        case 0: cout << "Fin del programa.\n"; break;
        default: cout << "Opcion no valida\n";
        }
    } while (op != 0);
    return 0;
}
