#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// Colores ANSI
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"
#define RED     "\033[31m"

// Función para crear separadores decorativos
void separador(string titulo, string color) {

    cout << color << BOLD;

    cout << "\n╔══════════════════════════════════════╗\n";

    cout << "║  " << titulo;

    int espacios = 36 - titulo.length();

    for (int i = 0; i < espacios; i++) {
        cout << " ";
    }

    cout << "║\n";

    cout << "╚══════════════════════════════════════╝\n";

    cout << RESET;
}

int main() {

    // Activar UTF-8
    SetConsoleOutputCP(CP_UTF8);

    // Activar colores ANSI en Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD dwMode = 0;

    GetConsoleMode(hOut, &dwMode);

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;

    SetConsoleMode(hOut, dwMode);

    // ==============================
    // 1. NUMEROS PARES
    // ==============================

    separador("1. NUMEROS PARES", CYAN);

    for (int i = 1; i <= 100; i++) {

        if (i % 2 == 0) {

            cout << CYAN << i << "\t" << RESET;
        }
    }

    cout << "\n";

    // ==============================
    // 2. DETENER EN 50
    // ==============================

    separador("2. DETENER EN 50", GREEN);

    for (int i = 1; i <= 100; i++) {

        if (i == 50) {

            cout << RED << BOLD;

            cout << "\n  Detenido en: " << i << "\n";

            cout << RESET;

            break;
        }

        cout << GREEN << i << "\t" << RESET;
    }

    cout << "\n";

    // ==============================
    // 3. SALTAR MULTIPLOS DE 10
    // ==============================

    separador("3. SALTAR MULTIPLOS DE 10", YELLOW);

    for (int i = 1; i <= 100; i++) {

        if (i % 10 == 0) {

            cout << RED << "[" << i << "]\t" << RESET;

            continue;
        }

        cout << YELLOW << i << "\t" << RESET;
    }

    cout << "\n";

    // ==============================
    // 4. SUMA DE 1 A 100
    // ==============================

    separador("4. SUMA DE 1 A 100", MAGENTA);

    int suma = 0;

    for (int i = 1; i <= 100; i++) {

        suma += i;
    }

    cout << MAGENTA << BOLD;

    cout << "\n  Suma total = " << suma << "\n";

    cout << "  Promedio   = " << suma / 100.0 << "\n";

    cout << RESET;

    // ==============================
    // FINAL
    // ==============================

    cout << "\n" << BOLD << GREEN;

    cout << "  Programa finalizado correctamente\n";

    cout << RESET << "\n";

    return 0;
}