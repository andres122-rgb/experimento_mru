// ============================================================
//  tiro_parabolico.cpp
//  Estudiante: Andres Felipe Arias Melo
//  Universidad Distrital Francisco José de Caldas
//  Materia: Elementos Computacionales
//
//  ¿Qué hace este programa?
//    1. Calcula el alcance y tiempo de vuelo para ángulos 0°-90° (paso 5°)
//    2. Muestra una tabla en pantalla con tres columnas
//    3. Identifica el ángulo de máximo alcance
//    4. Genera el archivo alcances.txt
//    5. Genera el script Gnuplot para graficar ángulo vs alcance
//
//  Fórmulas usadas:
//    v0x = v0 * cos(θ)
//    v0y = v0 * sin(θ)
//    t   = 2 * v0y / g
//    R   = v0x * t
//
//  Compilar:  g++ -o tiro_parabolico.exe tiro_parabolico.cpp
//  Ejecutar:  .\tiro_parabolico.exe
//  Graficar:  gnuplot grafico_tiro.gp
// ============================================================

#include <iostream>   // cout → imprimir en pantalla
#include <fstream>    // ofstream → escribir archivos
#include <cmath>      // cos(), sin(), M_PI → funciones matemáticas
#include <iomanip>    // setw(), fixed, setprecision → formato de tabla
#include <string>     // string

using namespace std;

int main() {

    // --- CONSTANTES FÍSICAS ---
    const double v0 = 30.0;   // velocidad inicial en m/s
    const double g  = 9.8;    // gravedad en m/s²
    const double PI = acos(-1.0);  // π calculado con precisión double

    // --- VARIABLES PARA RASTREAR EL MÁXIMO ALCANCE ---
    double max_alcance = 0.0;   // el mayor alcance encontrado
    int    angulo_max  = 0;     // ángulo que produce ese máximo

    // --- ABRIR ARCHIVO DE SALIDA alcances.txt ---
    ofstream archivo("alcances.txt");
    if (!archivo.is_open()) {
        cerr << "Error: no se pudo crear alcances.txt" << endl;
        return 1;
    }

    // Escribir encabezado del archivo
    archivo << "# angulo(grados)  alcance(m)  tiempo_vuelo(s)" << endl;

    // --- ENCABEZADO DE LA TABLA EN PANTALLA ---
    cout << fixed << setprecision(2);
    cout << "================================================" << endl;
    cout << "  Tiro Parabólico — v0 = 30 m/s, g = 9.8 m/s²  " << endl;
    cout << "================================================" << endl;
    cout << setw(12) << "Angulo (°)"
         << setw(16) << "Alcance (m)"
         << setw(20) << "Tiempo vuelo (s)" << endl;
    cout << "------------------------------------------------" << endl;

    // --- BUCLE PRINCIPAL: ángulos de 0° a 90° en pasos de 5° ---
    for (int angulo = 0; angulo <= 90; angulo += 5) {

        // Convertir grados a radianes para usar en cos() y sin()
        double rad = angulo * PI / 180.0;

        // Calcular componentes de la velocidad inicial
        double v0x = v0 * cos(rad);   // componente horizontal
        double v0y = v0 * sin(rad);   // componente vertical

        // Calcular tiempo total de vuelo: t = 2 * v0y / g
        double tiempo = 2.0 * v0y / g;

        // Calcular alcance horizontal: R = v0x * t
        double alcance = v0x * tiempo;

        // Mostrar fila en la tabla de pantalla
        cout << setw(12) << angulo
             << setw(16) << alcance
             << setw(20) << tiempo << endl;

        // Guardar datos en alcances.txt separados por espacios
        archivo << angulo << "  " << alcance << "  " << tiempo << endl;

        // Actualizar el máximo alcance si encontramos uno mayor
        if (alcance > max_alcance) {
            max_alcance = alcance;
            angulo_max  = angulo;
        }
    }

    // --- PIE DE TABLA ---
    cout << "------------------------------------------------" << endl;
    cout << endl;
    cout << ">>> Angulo de maximo alcance: " << angulo_max
         << " grados <<<" << endl;
    cout << ">>> Alcance maximo:           " << max_alcance
         << " m       <<<" << endl;
    cout << endl;

    archivo.close();
    cout << "Datos guardados en alcances.txt" << endl;

    // --- GENERAR SCRIPT GNUPLOT ---
    ofstream gp("grafico_tiro.gp");
    if (!gp.is_open()) {
        cerr << "Error: no se pudo crear grafico_tiro.gp" << endl;
        return 1;
    }

    gp << fixed << setprecision(2);
    gp << "set terminal png size 900,600 enhanced font 'Arial,14'\n"
       << "set output 'grafico_tiro.png'\n"
       << "set xlabel 'Angulo de lanzamiento (grados)'\n"
       << "set ylabel 'Alcance horizontal (m)'\n"
       << "set title 'Tiro Parabolico - Andres Arias - v0=30 m/s - Max alcance en "
       << angulo_max << " grados'\n"
       << "set grid\n"
       << "set key top right\n"
       << "plot 'alcances.txt' using 1:2 with linespoints pt 7 ps 1.2 lw 2 "
       << "title 'Alcance vs Angulo'\n";
    gp.close();

    cout << "Script Gnuplot generado: grafico_tiro.gp" << endl;
    cout << "Ejecuta: gnuplot grafico_tiro.gp" << endl;
    cout << endl;
    cout << "Proximos pasos Git:" << endl;
    cout << "  git add tiro_parabolico.cpp alcances.txt grafico_tiro.gp" << endl;
    cout << "  git commit -m \"Tiro parabolico en C++\"" << endl;

    return 0;
}