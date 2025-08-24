#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// Convierte resistencia en ohmios a temperatura en grados Celsius
// usando modelo cuadrático ajustado a datos del NTC B57164K0102
double calcularTemperaturaExacta(double R) {
    if (R <= 0) {
        throw invalid_argument("La resistencia debe ser positiva.");
    }

    double lnR = log(R);

    // Fórmula cuadrática ajustada a la tabla del fabricante
    double T = 1.6268 * pow(lnR, 2)
             - 47.1438 * lnR
             + 273.1047;

    return T; // sin redondear
}

// Redondear temperatura: de .5 para arriba al entero superior, si no al inferior
double redondearA0_5(double T) {
    double parte_entera = floor(T);
    double decimal = T - parte_entera;
    if (decimal < 0.5)
        return parte_entera;
    else
        return parte_entera + 1.0;
}

int main() {
    double resistencia;
    char continuar;

    do {
        cout << "Ingrese la resistencia en ohmios: ";
        cin >> resistencia;

        try {
            double tempExacta = calcularTemperaturaExacta(resistencia);
            double tempRedondeada = redondearA0_5(tempExacta);

            // Mostrar resultados
            cout << "\n--- RESULTADO ---" << endl;
            cout << fixed << setprecision(2);
            cout << "Temperatura exacta:      " << tempExacta << " °C" << endl;
            cout << fixed << setprecision(1);
            cout << "Temperatura redondeada:  " << tempRedondeada << " °C" << endl;

        } catch (const exception& e) {
            cerr << "Error: " << e.what() << endl;
        }

        cout << "\n¿Desea convertir otra resistencia? (s/n): ";
        cin >> continuar;
        cout << endl;

    } while (continuar == 's' || continuar == 'S');

    cout << "Programa finalizado. Gracias." << endl;
    return 0;
}
