// ============================================================
//  calcular_velocidad.cpp
//  Experimento: Movimiento Rectilíneo Uniforme (MRU)
//  Integrantes: Andres Arias
//
//  ¿Qué hace este programa?
//    1. Lee los datos de tiempo y posición desde datos_mru.txt
//    2. Calcula la velocidad usando v = Δx / Δt
//    3. Guarda el resultado en velocidad.txt
//    4. Genera automáticamente el script graficar_mejorado.gp
//       con el título personalizado (integrantes + velocidad)
//
//  Compilar:  g++ -o calcular_velocidad calcular_velocidad.cpp
//  Ejecutar:  ./calcular_velocidad
//  Graficar:  gnuplot graficar_mejorado.gp
// ============================================================
 
#include <iostream>   // cout, cerr  → imprimir en pantalla
#include <fstream>    // ifstream, ofstream → leer y escribir archivos
#include <sstream>    // istringstream → procesar cada línea del archivo
#include <vector>     // vector<> → guardar lista de puntos
#include <string>     // string → manejar texto
#include <iomanip>    // fixed, setprecision → formatear decimales
 
using namespace std;
 
// ------------------------------------------------------------
//  Estructura Punto
//  Guarda un par (tiempo, posicion) leído del archivo de datos
// ------------------------------------------------------------
struct Punto {
    double tiempo;    // tiempo en segundos
    double posicion;  // posición en metros
};
 
// ------------------------------------------------------------
//  Función: leerDatos
//  Lee el archivo de texto línea por línea.
//  Ignora las líneas vacías o que empiezan con '#' (comentarios).
//  Devuelve un vector con todos los puntos válidos.
// ------------------------------------------------------------
vector<Punto> leerDatos(const string& nombreArchivo) {
    vector<Punto> datos;          // aquí guardaremos los puntos leídos
 
    ifstream archivo(nombreArchivo);  // abrir el archivo en modo lectura
 
    // Verificar que el archivo existe y se pudo abrir
    if (!archivo.is_open()) {
        cerr << "Error: no se pudo abrir el archivo '" << nombreArchivo << "'" << endl;
        cerr << "Asegurate de que datos_mru.txt esté en la misma carpeta." << endl;
        exit(1);  // terminar el programa con error
    }
 
    string linea;
    // Leer el archivo línea por línea
    while (getline(archivo, linea)) {
 
        // Ignorar líneas vacías
        if (linea.empty()) continue;
 
        // Ignorar líneas de comentario (empiezan con '#')
        if (linea[0] == '#') continue;
 
        // Convertir la línea en un flujo para extraer los números
        istringstream ss(linea);
        Punto p;
 
        // Intentar leer dos números: tiempo y posición
        if (ss >> p.tiempo >> p.posicion) {
            datos.push_back(p);  // agregar el punto a la lista
        }
    }
 
    archivo.close();  // cerrar el archivo al terminar
    return datos;
}
 
// ------------------------------------------------------------
//  Función: guardarVelocidad
//  Escribe el resultado del cálculo en velocidad.txt
// ------------------------------------------------------------
void guardarVelocidad(double velocidad, const Punto& primero) {
    ofstream salida("velocidad.txt");
 
    if (!salida.is_open()) {
        cerr << "Error: no se pudo crear velocidad.txt" << endl;
        return;
    }
 
    salida << fixed << setprecision(2);
    salida << "Velocidad del movil: " << velocidad << " m/s" << endl;
    salida << "Formula: posicion(t) = " << primero.posicion
           << " + " << velocidad << " * t" << endl;
    salida << "Posicion inicial: " << primero.posicion << " m" << endl;
 
    salida.close();
    cout << "Resultado guardado en velocidad.txt" << endl;
}
 
// ------------------------------------------------------------
//  Función: generarScriptGnuplot
//  Crea el archivo .gp que Gnuplot necesita para graficar.
//  El título incluye los nombres de los integrantes y la velocidad.
// ------------------------------------------------------------
void generarScriptGnuplot(double velocidad) {
    ofstream gp("graficar_mejorado.gp");
 
    if (!gp.is_open()) {
        cerr << "Error: no se pudo crear graficar_mejorado.gp" << endl;
        return;
    }
 
    // Usar fixed con 2 decimales para la velocidad en el título
    gp << fixed << setprecision(2);
 
    // --- Configuración general del gráfico ---
    gp << "# Configuracion del formato de salida (imagen PNG)\n";
    gp << "set terminal png size 900,600 enhanced font 'Arial,14'\n";
    gp << "set output 'grafico_mejorado.png'\n\n";
 
    // --- Etiquetas de los ejes ---
    gp << "# Etiquetas de los ejes\n";
    gp << "set xlabel 'Tiempo (s)'\n";
    gp << "set ylabel 'Posicion (m)'\n\n";
 
    // --- Título personalizado (Tarea extra obligatoria) ---
    // Incluye el nombre de los integrantes y la velocidad calculada
    gp << "# Titulo personalizado con integrantes y velocidad calculada\n";
    gp << "set title 'MRU - Integrantes: Ana y Luis - Velocidad: "
       << velocidad << " m/s'\n\n";
 
    // --- Opciones visuales ---
    gp << "# Activar cuadricula y posicion de la leyenda\n";
    gp << "set grid\n";
    gp << "set key top left\n\n";
 
    // --- Ajuste lineal (mínimos cuadrados) ---
    // Gnuplot calcula automáticamente m (pendiente = velocidad) y b (posición inicial)
    gp << "# Definir funcion lineal para el ajuste: f(t) = m*t + b\n";
    gp << "f(t) = m*t + b\n";
    gp << "fit f(t) 'datos_mru.txt' using 1:2 via m, b\n\n";
 
    // --- Graficar puntos y recta de ajuste ---
    gp << "# Graficar: puntos experimentales + recta de ajuste con ecuacion\n";
    gp << "plot 'datos_mru.txt' using 1:2 with points pt 7 ps 1.5 \\\n";
    gp << "     title 'Datos experimentales', \\\n";
    gp << "     f(t) with lines lw 3 \\\n";
    gp << "     title sprintf('Ajuste: pos = %.2f*t + %.2f', m, b)\n";
 
    gp.close();
    cout << "Script Gnuplot generado: graficar_mejorado.gp" << endl;
    cout << "Ejecuta:  gnuplot graficar_mejorado.gp" << endl;
}
 
// ------------------------------------------------------------
//  Función principal (main)
//  Coordina todos los pasos del programa
// ------------------------------------------------------------
int main() {
 
    cout << "=== Calculo de velocidad (MRU) ===" << endl;
    cout << endl;
 
    // --- PASO 1: Leer los datos del archivo ---
    cout << "Leyendo datos desde datos_mru.txt..." << endl;
    vector<Punto> datos = leerDatos("datos_mru.txt");
 
    // Verificar que haya suficientes puntos para calcular
    if (datos.size() < 2) {
        cerr << "Error: se necesitan al menos 2 puntos de datos." << endl;
        return 1;
    }
 
    cout << "Puntos leidos: " << datos.size() << endl;
    cout << endl;
 
    // --- PASO 2: Tomar el primer y último punto ---
    Punto primero = datos.front();  // primer punto (t=0, x=posicion_inicial)
    Punto ultimo  = datos.back();   // último punto
 
    // Mostrar los puntos usados para el cálculo
    cout << fixed << setprecision(2);
    cout << "Punto inicial: t = " << primero.tiempo
         << " s,  x = " << primero.posicion << " m" << endl;
    cout << "Punto final:   t = " << ultimo.tiempo
         << " s,  x = " << ultimo.posicion  << " m" << endl;
    cout << endl;
 
    // --- PASO 3: Calcular velocidad con la fórmula del MRU ---
    // v = Δx / Δt  =  (x_final - x_inicial) / (t_final - t_inicial)
    double delta_t   = ultimo.tiempo    - primero.tiempo;    // variación de tiempo
    double delta_x   = ultimo.posicion  - primero.posicion;  // variación de posición
    double velocidad = delta_x / delta_t;                    // velocidad en m/s
 
    // Mostrar el cálculo paso a paso
    cout << "Calculo:" << endl;
    cout << "  delta_t  = " << ultimo.tiempo   << " - " << primero.tiempo
         << " = " << delta_t << " s" << endl;
    cout << "  delta_x  = " << ultimo.posicion << " - " << primero.posicion
         << " = " << delta_x << " m" << endl;
    cout << "  velocidad = delta_x / delta_t = "
         << delta_x << " / " << delta_t << " = " << velocidad << " m/s" << endl;
    cout << endl;
    cout << ">>> Velocidad calculada: " << velocidad << " m/s <<<" << endl;
    cout << ">>> Posicion inicial:    " << primero.posicion << " m    <<<" << endl;
    cout << ">>> Ecuacion: posicion(t) = " << primero.posicion
         << " + " << velocidad << " * t        <<<" << endl;
    cout << endl;
 
    // --- PASO 4: Guardar resultado en velocidad.txt ---
    guardarVelocidad(velocidad, primero);
 
    // --- PASO 5: Generar el script de Gnuplot ---
    generarScriptGnuplot(velocidad);
 
    cout << endl;
    cout << "Listo. Proximos pasos:" << endl;
    cout << "  1. gnuplot graficar_mejorado.gp   (genera la imagen)" << endl;
    cout << "  2. git add calcular_velocidad.cpp velocidad.txt graficar_mejorado.gp" << endl;
    cout << "  3. git commit -m \"Calcula velocidad MRU con C++\"" << endl;
    cout << "  4. git push origin calculo_velocidad" << endl;
 
    return 0;  // 0 significa que el programa terminó sin errores
}