#include <iostream> 
#include <cmath> // se usa para log y pow
#include <vector> // se usa para almacenar los datos de temperatura y resistencia
#include <iomanip> // se usa para formatear la salida
using namespace std;

// Estructura para almacenar pares de datos temperatura-resistencia
struct Punto {
    double temperatura;
    double resistencia;
};

// Calcula logaritmo natural y su cuadrado para regresión cuadrática
void calcularLogaritmos(const vector<Punto>& datos,
                        vector<double>& lnR,
                        vector<double>& lnR2,
                        vector<double>& T) {
    for (const auto& punto : datos) {
        double logR = log(punto.resistencia);
        lnR.push_back(logR);
        lnR2.push_back(pow(logR, 2));
        T.push_back(punto.temperatura);
    }
}

// Resuelve el sistema de ecuaciones normales para regresión cuadrática
void regresionCuadratica(const vector<double>& lnR2,
                         const vector<double>& lnR,
                         const vector<double>& T,
                         double& a, double& b, double& c) {
    int n = T.size(); // T.size() se usa para obtener el número de puntos
    double sumX2 = 0, sumX = 0, sum1 = 0;
    double sumX2X2 = 0, sumX2X = 0, sumX2Y = 0;
    double sumXX = 0, sumXY = 0;
    double sumY = 0;

    for (int i = 0; i < n; ++i) {
        sumX2 += lnR2[i];
        sumX += lnR[i];
        sum1 += 1;

        sumX2X2 += lnR2[i] * lnR2[i];
        sumX2X += lnR2[i] * lnR[i];
        sumX2Y += lnR2[i] * T[i];

        sumXX += lnR[i] * lnR[i];
        sumXY += lnR[i] * T[i];

        sumY += T[i];
    }

    double D = sumX2X2 * (sumXX * sum1 - sumX * sumX)
             - sumX2X * (sumX2X * sum1 - sumX * sumX2)
             + sumX2 * (sumX2X * sumX - sumXX * sumX2);

    a = (sumX2Y * (sumXX * sum1 - sumX * sumX)
       - sumX2X * (sumXY * sum1 - sumX * sumY)
       + sumX2 * (sumXY * sumX - sumXX * sumY)) / D;

    b = (sumX2X2 * (sumXY * sum1 - sumX * sumY)
       - sumX2Y * (sumX2X * sum1 - sumX * sumX2)
       + sumX2 * (sumX2X * sumY - sumXY * sumX2)) / D;

    c = (sumX2X2 * (sumXX * sumY - sumXY * sumX)
       - sumX2X * (sumX2X * sumY - sumXY * sumX2)
       + sumX2Y * (sumX2X * sumX - sumXX * sumX2)) / D;
}

// Redondear temperatura a múltiplos de 0.5 de forma coherente
double redondearA0_5(double T) {
    double parte_entera = floor(T);
    double decimal = T - parte_entera;
    if (decimal < 0.25)
        return parte_entera;
    else if (decimal < 0.75)
        return parte_entera + 0.5;
    else
        return parte_entera + 1.0;
}

int main() {
    // Datos reales del NTC B57164K0102 (de -20 a 60 °C)
    vector<Punto> datos = {
        {-20, 8292}, {-15, 6359}, {-10, 4920}, {-5, 3828},
        {0, 3003}, {5, 2377}, {10, 1896}, {15, 1521},
        {20, 1228}, {25, 1000}, {30, 817.8}, {35, 673.4},
        {40, 557.5}, {45, 463.6}, {50, 387.4}, {55, 323.7}, {60, 272.0}
    };

    vector<double> lnR, lnR2, T;
    calcularLogaritmos(datos, lnR, lnR2, T);

    double a, b, c;
    regresionCuadratica(lnR2, lnR, T, a, b, c);

    cout << fixed << setprecision(6);
    cout << "\nCoeficientes de la regresion cuadratica:\n";
    cout << "a = " << a << ", b = " << b << ", c = " << c << "\n";

    // Interfaz de usuario para ingresar resistencias
    double resistencia;
    char continuar;
    do {
        cout << "\nIngrese la resistencia en ohmios: ";
        cin >> resistencia;

        try {
            if (resistencia <= 0) throw invalid_argument("La resistencia debe ser positiva.");

            double lnR = log(resistencia);
            double tempExacta = a * pow(lnR, 2) + b * lnR + c;
            double tempRedondeada = redondearA0_5(tempExacta);

            cout << fixed << setprecision(2);
            cout << "\n--- RESULTADO ---\n";
            cout << "Temperatura exacta:      " << tempExacta << " °C\n";
            cout << fixed << setprecision(1);
            cout << "Temperatura redondeada:  " << tempRedondeada << " °C\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << endl;
        }

        cout << "\nDesea convertir otra resistencia? (s/n): ";
        cin >> continuar;
    } while (continuar == 's' || continuar == 'S');

    cout << "\nPrograma finalizado. Gracias." << endl;
    return 0;
}