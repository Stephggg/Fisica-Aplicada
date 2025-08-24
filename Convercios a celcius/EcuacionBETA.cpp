#include <iostream>     // Librería para entrada y salida estándar
#include <iomanip>      // Librería para manipular la salida (setprecision, fixed)
#include <cmath>        // Librería para funciones matemáticas como log y ceil
using namespace std;

// Constantes del termistor NTC B57164K0102
const double BETA = 3730.0;              // Constante B del termistor
const double T0_KELVIN = 298.15;         // Temperatura de referencia (25 °C en Kelvin)
const double R0 = 1000.0;                // Resistencia a 25 °C (en ohmios)
const double ERROR_MAX = 0.5;            // Margen máximo de error permitido (en °C)

// Función para redondear: si la parte decimal es .5 o más, redondea hacia arriba; si es menor, hacia abajo
double redondearA0_5(double valor) {
    double parte_entera = floor(valor);
    double decimal = valor - parte_entera;
    if (decimal < 0.5)
        return parte_entera;
    else
        return parte_entera + 1.0;
}

// Conversión de resistencia (ohmios) a temperatura (°C) usando la ecuación Beta
double convertirOhmACelsius(double R) {
    double inv_T = (1.0 / T0_KELVIN) + (1.0 / BETA) * log(R / R0); // Calcula el inverso de la temperatura en Kelvin
    double T_K = 1.0 / inv_T;                                      // Obtiene la temperatura en Kelvin
    double T_C = T_K - 273.15;                                     // Convierte de Kelvin a Celsius
    return T_C;
}

int main() {
    double resistencia, tempExacta, tempRedondeada; // Variables para la resistencia y temperaturas
    char continuar;                                 // Variable para controlar si el usuario desea continuar

    do {
        cout << "Ingrese la resistencia medida en ohmios: ";
        cin >> resistencia;                         // Lee la resistencia ingresada por el usuario

        // Calcular temperatura exacta
        tempExacta = convertirOhmACelsius(resistencia);

        // Redondear a múltiplos de 0.5
        tempRedondeada = redondearA0_5(tempExacta);

        // Calcular error absoluto
        double error = fabs(tempExacta - tempRedondeada);

        // Mostrar resultados
        cout << "\n--- Resultados ---" << endl;
        cout << "Temperatura exacta:       " << tempExacta << " °C" << endl;
        cout << fixed << setprecision(2);
        cout << "Temperatura redondeada:   " << tempRedondeada << " °C" << endl;
        cout << "Error absoluto:           " << error << " °C" << endl;

        // Validar margen de error
        if (error > ERROR_MAX) {
            cout << "ADVERTENCIA: El error excede el maximo permitido (" << ERROR_MAX << " °C)" << endl;
        } else {
            cout << "OK: El error esta dentro del margen permitido." << endl;
        }

        // Repetir si desea
        cout << "\nDesea ingresar otro valor? (s/n): ";
        cin >> continuar;
        cout << endl;

    } while (continuar == 's' || continuar == 'S'); // Repite mientras el usuario ingrese 's' o 'S'

    cout << "Programa finalizado. Gracias." << endl; // Mensaje de despedida
    return 0;
}