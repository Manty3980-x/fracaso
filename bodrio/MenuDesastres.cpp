#include "MenuDesastres.h"
#include "ConsolaVisual.h"
#include "SimuladorDesastre.h"
#include "SimuladorCalor.h"
#include "SimuladorLluvia.h"
#include "SimuladorSismo.h"
#include <iostream>

using namespace std;

void MenuDesastres::mostrarPantallaInicio() {
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "=========================================================================\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "    SIMULACIÓN DE DESASTRES NATURALES Y GESTIÓN DE RIESGOS AMBIENTALES   \n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "=========================================================================\n\n";

    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    cout << "  Elija el fenómeno ambiental que desea analizar y simular en matriz:\n\n";

    ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
    cout << "    [1] CALOR EXTREMO Y RADIACIÓN SOLAR\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "        -> Evalúa temperatura por horas, nubosidad y nivel de rayos UV.\n\n";

    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "    [2] LLUVIAS EXTREMAS E INUNDACIONES\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "        -> Simula filtración, escorrentía y acumulación según el relieve.\n\n";

    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
    cout << "    [3] MOVIMIENTOS TELÚRICOS / TERREMOTOS\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "        -> Modela ondas sísmicas y resistencia estructural de viviendas.\n\n";

    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    cout << "    [0] Salir del programa\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "-------------------------------------------------------------------------\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
}

void MenuDesastres::iniciar() {
    int opcion;
    char volver;

    do {
        ConsolaVisual::limpiarPantalla();
        mostrarPantallaInicio();
        cout << "  Ingrese su opción (0-3): ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = -1;
        } else {
            cin.ignore(1000, '\n');
        }

        if (opcion == 0) {
            break;
        }

        ConsolaVisual::limpiarPantalla();
        SimuladorDesastre* simulador = NULL;

        switch (opcion) {
            case 1:
                simulador = new SimuladorCalor();
                break;
            case 2:
                simulador = new SimuladorLluvia();
                break;
            case 3:
                simulador = new SimuladorSismo();
                break;
            default:
                ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                cout << "Opción inválida. Debe elegir un número entre 0 y 3.\n";
                ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
                break;
        }

        if (simulador != NULL) {
            simulador->pedirDatosUsuario();
            simulador->calcularEscenario();
            simulador->simularEnMatriz();
            simulador->mostrarRecomendaciones();
            delete simulador;
        }

        cout << "\n¿Desea volver al menú principal? (s/n): ";
        cin >> volver;
        cin.ignore(1000, '\n');

    } while (volver == 's' || volver == 'S');

    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "=========================================================================\n";
    cout << "   Gracias por utilizar el Simulador de Desastres Naturales.             \n";
    cout << "=========================================================================\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
}
