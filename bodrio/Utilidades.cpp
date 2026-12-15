#include "Utilidades.h"
#include "ConsolaVisual.h"
#include <iostream>
#include <sstream>

using namespace std;

string formatearHora(int hora24) {
    int h = ((hora24 % 24) + 24) % 24;
    ostringstream ss;
    if (h < 10) ss << "0";
    ss << h << ":00";
    return ss.str();
}

int leerEntero(const string& mensaje, int minVal, int maxVal) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minVal && valor <= maxVal) {
            cin.ignore(1000, '\n');
            return valor;
        }
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [!] Valor inválido. Ingrese un número entre " << minVal << " y " << maxVal << ".\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double leerDecimal(const string& mensaje, double minVal, double maxVal) {
    double valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minVal && valor <= maxVal) {
            cin.ignore(1000, '\n');
            return valor;
        }
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  [!] Número inválido. Ingrese un valor entre " << minVal << " y " << maxVal << ".\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void esperarEnter() {
    cout << "\nPresione ENTER para iniciar la animación en matriz...";
    cin.get();
}
