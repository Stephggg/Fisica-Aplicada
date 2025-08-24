import java.util.Scanner;

public class NTCConverter {

    /**
     * Convierte resistencia del NTC (Ohmios) a temperatura (°C)
     * usando modelo cuadrático en ln(R) con alta precisión.
     */
    public static double ntcResistanceToTemp(double R) {
        if (R <= 0) {
            throw new IllegalArgumentException("La resistencia debe ser positiva.");
        }

        // Coeficientes ajustados vía regresión cuadrática en ln(R)
        double lnR = Math.log(R);
        double T = 1.6268 * Math.pow(lnR, 2)
                 - 47.1438 * lnR
                 + 273.1047;

        // Redondeo al múltiplo de 0.5 más cercano
        T = Math.round(T * 2.0) / 2.0;
        return T;
    }

    public static void main(String[] args) {
        double[ ][ ] testCases = {
            {8292.0, -20.0}, {6359.0, -15.0}, {4920.0, -10.0}, {3828.0, -5.0},
            {3003.0, 0.0}, {2377.0, 5.0}, {1896.0, 10.0}, {1521.0, 15.0},
            {1228.0, 20.0}, {1000.0, 25.0}, {817.8, 30.0}, {673.4, 35.0},
            {557.5, 40.0}, {463.6, 45.0}, {387.4, 50.0}, {323.7, 55.0}, {272.0, 60.0}
        };

        System.out.printf("%-18s %-18s %-18s %-15s\n", "Resistencia (Ohm)", "Esperado (°C)", "Calculado (°C)", "Diferencia (°C)");
        System.out.println("-------------------------------------------------------------------------------");

        for (double[] test : testCases) {
            double R = test[0];
            double esperado = test[1];
            double calculado = ntcResistanceToTemp(R);
            double diferencia = Math.abs(calculado - esperado);

            System.out.printf("%-18.1f %-18.1f %-18.1f %-15.2f\n", R, esperado, calculado, diferencia);
        }

        // Entrada interactiva
        Scanner scanner = new Scanner(System.in);
        System.out.print("\nIngrese la resistencia del NTC en ohmios: ");
        try {
            double entrada = scanner.nextDouble();
            double temperatura = ntcResistanceToTemp(entrada);
            System.out.println("Temperatura estimada: " + temperatura + " °C");
        } catch (Exception e) {
            System.out.println("Error: " + e.getMessage());
        }
        scanner.close();
    }
}
