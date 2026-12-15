#include "SimuladorSismo.h"
#include "ConsolaVisual.h"
#include "Utilidades.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include <algorithm>

using namespace std;

SimuladorSismo::SimuladorSismo() : SimuladorDesastre(10, 32) {
    suelos[0].nombre = "Suelo Rocoso / Firme (Alta rigidez)";
    suelos[0].descripcion = "Cerro o roca sólida; transmite el sismo sin amplificarlo (menor sacudida).";
    suelos[0].amplificacion = 1.0;

    suelos[1].nombre = "Suelo Intermedio / Grava Compacta";
    suelos[1].descripcion = "Tierra firme y compacta común en ciudades; vibración moderada/normal.";
    suelos[1].amplificacion = 1.35;

    suelos[2].nombre = "Suelo Blando / Arenoso o Relleno";
    suelos[2].descripcion = "Arena suelta, humedad o relleno; amplifica las ondas como gelatina (mayor daño).";
    suelos[2].amplificacion = 1.85;

    construcciones[0].nombre = "Concreto Armado con Norma Sismorresistente";
    construcciones[0].descripcion = "Edificación moderna con columnas, vigas y planos técnicos; soporta sismos fuertes.";
    construcciones[0].resistencia = 100;

    construcciones[1].nombre = "Ladrillo / Albañilería sin refuerzo estructural";
    construcciones[1].descripcion = "Autoconstrucción o muros sin columnas adecuadas; puede agrietarse en sismos medios.";
    construcciones[1].resistencia = 60;

    construcciones[2].nombre = "Adobe / Quincha o Construcción Antigua";
    construcciones[2].descripcion = "Paredes de barro, madera o material antiguo; muy frágil ante movimientos bruscos.";
    construcciones[2].resistencia = 32;

    magnitudSimulada = 6.5;
    magnitudPrevia = 0.0;
    porcentajeFatigaPrevia = 0;

    saludEdificios.assign(filas, vector<int>(columnas, -1));
    resistenciaInicial.assign(filas, vector<int>(columnas, -1));
}

void SimuladorSismo::pedirDatosUsuario() {
    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
    cout << "=================================================================\n";
    cout << "     CONFIGURACIÓN: MOVIMIENTOS TELÚRICOS / ANÁLISIS SÍSMICO     \n";
    cout << "=================================================================\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);

    cout << "1) Tipo de suelo donde se asienta su localidad:\n";
    for (int i = 0; i < 3; ++i) {
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "   " << (i + 1) << ". " << suelos[i].nombre << "\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "      -> " << suelos[i].descripcion << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tipoSuelo = leerEntero("   Seleccione suelo (1-3): ", 1, 3) - 1;

    cout << "\n2) Tipo de edificación predominante:\n";
    for (int i = 0; i < 3; ++i) {
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "   " << (i + 1) << ". " << construcciones[i].nombre << "\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "      -> " << construcciones[i].descripcion << "\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    tipoConstruccion = leerEntero("   Seleccione construcción (1-3): ", 1, 3) - 1;

    cout << "\n3) Magnitud del sismo a simular en escala Mw (3.0 a 9.0):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Escenario principal: 3.0-4.9 = leve | 5.0-6.9 = moderado/fuerte | >=7.0 = terremoto mayor]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    magnitudSimulada = leerDecimal("   Ingrese magnitud Mw a simular: ", 3.0, 9.0);

    cout << "\n4) Distancia al epicentro o falla geológica en km (5 a 400):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Factor clave: 5-30 km = epicentro muy cercano (impacto alto) | >150 km = lejano]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    distanciaKm = leerDecimal("   Ingrese distancia en km: ", 5.0, 400.0);

    cout << "\n5) Profundidad focal del sismo en km (10 a 300):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Factor clave: <60 km = superficial (sacudida muy brusca) | >150 km = profundo (se disipa)]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    profundidadKm = leerDecimal("   Ingrese profundidad en km: ", 10.0, 300.0);

    cout << "\n6) Contexto de los últimos 3 a 6 meses (modificador de fatiga previa):\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "   [Nota: No cambia la magnitud simulada arriba; ajusta el desgaste previo de las estructuras]\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "   1. Sin movimientos perceptibles\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "      -> Estructuras sin desgaste sísmico reciente (0% fatiga previa).\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "   2. Temblores leves aislados (< 5.0 Mw)\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "      -> Vibraciones menores recientes (desgaste mínimo).\n";
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "   3. Un sismo moderado/fuerte o enjambre reciente (>= 5.0 Mw)\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
    cout << "      -> Las edificaciones ya soportaron esfuerzo previo y microfisuras.\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    historialReciente = leerEntero("   Seleccione opción (1-3): ", 1, 3);

    if (historialReciente == 1) {
        magnitudPrevia = 0.0;
    } else if (historialReciente == 2) {
        magnitudPrevia = leerDecimal("   Ingrese Mw aproximado del último temblor leve que recuerde (2.0 a 4.9): ", 2.0, 4.9);
    } else {
        magnitudPrevia = leerDecimal("   Ingrese Mw aproximado del último sismo fuerte que recuerde (5.0 a 8.5): ", 5.0, 8.5);
    }
}

void SimuladorSismo::calcularEscenario() {
    double distHipocentral = sqrt(distanciaKm * distanciaKm + profundidadKm * profundidadKm);
    double factorAtenuacion = 1.05 / (1.0 + (distHipocentral / 135.0));

    if (historialReciente == 1) {
        porcentajeFatigaPrevia = 0;
    } else if (historialReciente == 2) {
        porcentajeFatigaPrevia = max(1, min(5, static_cast<int>(round((magnitudPrevia - 1.5) * 1.4))));
    } else {
        porcentajeFatigaPrevia = max(6, min(18, static_cast<int>(round(6.0 + (magnitudPrevia - 5.0) * 3.4))));
    }

    intensidadSuperficie = magnitudSimulada * factorAtenuacion * suelos[tipoSuelo].amplificacion;
    if (intensidadSuperficie > 9.5) intensidadSuperficie = 9.5;

    intensidadMercalli = min(10, max(1, static_cast<int>(round(intensidadSuperficie * 1.15))));

    if (intensidadSuperficie < 3.6) {
        nivelEvento = 0;
        diagnostico = "TEMBLOR IMPERCEPTIBLE O MUY LEVE: Onda disipada por gran distancia/profundidad.";
    } else if (intensidadSuperficie < 5.3) {
        nivelEvento = 1;
        diagnostico = "TEMBLOR LEVE A MODERADO: Sacudida perceptible sin daños estructurales.";
    } else if (intensidadSuperficie < 7.0) {
        nivelEvento = 2;
        diagnostico = "SISMO FUERTE: Ondas amplificadas por cercanía/suelo; agrietamiento en muros vulnerables.";
    } else {
        nivelEvento = 3;
        diagnostico = "TERREMOTO DESTRUCTIVO: Epicentro cercano/superficial y alta aceleración del suelo.";
    }

    int baseRes = construcciones[tipoConstruccion].resistencia;
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            if (i % 2 == 1 && j % 3 == 1) {
                int variacion = (rand() % 31) - 15;
                int resNominal = max(15, baseRes + (baseRes * variacion) / 100);
                resistenciaInicial[i][j] = resNominal;
                saludEdificios[i][j] = max(10, (resNominal * (100 - porcentajeFatigaPrevia)) / 100);
            } else {
                resistenciaInicial[i][j] = -1;
                saludEdificios[i][j] = -1;
            }
        }
    }

    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "=== EVALUACIÓN GEOTÉCNICA Y SÍSMICA ===\n\n";
    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
    cout << "  Magnitud Simulada     : " << fixed << setprecision(1) << magnitudSimulada << " Mw (Distancia hipocentral: " << distHipocentral << " km)\n";
    cout << "  Suelo / Amplificación : " << suelos[tipoSuelo].nombre << " (x" << fixed << setprecision(2) << suelos[tipoSuelo].amplificacion << ")\n";
    if (historialReciente == 1) {
        cout << "  Contexto 3 a 6 meses  : Sin sismos perceptibles (Fatiga estructural previa: 0%)\n";
    } else {
        cout << "  Contexto 3 a 6 meses  : Último evento ~" << fixed << setprecision(1) << magnitudPrevia
             << " Mw (Fatiga estructural previa: -" << porcentajeFatigaPrevia << "%)\n";
    }
    cout << "  Intensidad Superficie : " << fixed << setprecision(1) << intensidadSuperficie << " | Escala Mercalli: Grado " << intensidadMercalli << "/X\n";
    ConsolaVisual::fijarColor(nivelEvento >= 2 ? ConsolaVisual::ROJO : ConsolaVisual::AMARILLO);
    cout << "  Resultado             : " << diagnostico << "\n";
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
    esperarEnter();
}

void SimuladorSismo::simularEnMatriz() {
    ConsolaVisual::limpiarPantalla();
    ConsolaVisual::ocultarCursor(true);

    int duracionSegundos = 27;
    int totalPasos = columnas + 2;

    ostringstream ssContexto;
    if (historialReciente == 1) {
        ssContexto << "3-6m: Sin sismos (0% fatiga)";
    } else {
        ssContexto << "3-6m: Últ. " << fixed << setprecision(1) << magnitudPrevia
                   << " Mw (-" << porcentajeFatigaPrevia << "% res.)";
    }
    string textoHistorial = ssContexto.str();

    for (int frenteOndaS = 0; frenteOndaS <= totalPasos; ++frenteOndaS) {
        int seg = (frenteOndaS * duracionSegundos) / totalPasos;
        int frenteOndaP = frenteOndaS + 5;

        int intactos = 0, agrietados = 0, colapsados = 0;

        for (int i = 0; i < filas; ++i) {
            for (int j = 0; j < columnas; ++j) {
                if (saludEdificios[i][j] != -1) {
                    if (nivelEvento >= 1 && j == frenteOndaS) {
                        double atenuacionCiudad = 1.0 - (0.18 * j / columnas);
                        double factorLocal = 0.80 + (rand() % 41) / 100.0;
                        int dano = static_cast<int>((intensidadSuperficie - 2.5) * 11.5 * suelos[tipoSuelo].amplificacion * atenuacionCiudad * factorLocal);
                        if (dano < 2) dano = 2;
                        saludEdificios[i][j] = max(0, saludEdificios[i][j] - dano);
                    }

                    if (saludEdificios[i][j] == 0) colapsados++;
                    else if (saludEdificios[i][j] < (resistenciaInicial[i][j] * 55) / 100) agrietados++;
                    else intactos++;
                }
            }
        }

        ConsolaVisual::moverCursorInicio();
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "=====================================================================\n";
        cout << "  SIMULACIÓN SÍSMICA EN TIEMPO REAL  |  TIEMPO: ";
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "T + " << setw(2) << seg << " seg";
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << " / " << duracionSegundos << " seg   \n";
        cout << "=====================================================================\n";

        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "  [DATOS INGRESADOS] Suelo: " << suelos[tipoSuelo].nombre << "        \n";
        cout << "                     Edificación: " << construcciones[tipoConstruccion].nombre << "\n";
        cout << "                     Simulacro: " << fixed << setprecision(1) << magnitudSimulada
             << " Mw | Dist.: " << distanciaKm << " km | Prof.: " << profundidadKm << " km   \n";
        cout << "                     Contexto: " << textoHistorial << "                \n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
        cout << "  -------------------------------------------------------------------\n";

        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "  Intactos [H]: " << setw(2) << intactos << "  |  "
             << "Agrietados [/]: " << setw(2) << agrietados << "  |  "
             << "Colapsados [X]: " << setw(2) << colapsados << "        \n";

        cout << "  Sismógrafo    : [";
        int amplitudVis = (nivelEvento == 0) ? 1 : (frenteOndaS < totalPasos ? nivelEvento * 6 : 2);
        ConsolaVisual::fijarColor(nivelEvento >= 2 ? ConsolaVisual::ROJO : ConsolaVisual::CIAN);
        for (int s = 0; s < 20; ++s) {
            if (abs(s - 10) <= amplitudVis && ((s + frenteOndaS) % 2 == 0)) cout << "^";
            else cout << "-";
        }
        ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
        cout << "]          \n";

        cout << "  +----------------------------------------------------------------+\n";
        for (int i = 0; i < filas; ++i) {
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "  |";
            for (int j = 0; j < columnas; ++j) {
                bool enOndaS = (nivelEvento >= 1) && (abs(j - frenteOndaS) <= 1);
                bool enOndaP = (nivelEvento >= 1) && (j == frenteOndaP);

                if (saludEdificios[i][j] != -1) {
                    if (saludEdificios[i][j] == 0) {
                        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                        cout << "X ";
                    } else if (saludEdificios[i][j] < (resistenciaInicial[i][j] * 55) / 100) {
                        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
                        cout << "/ ";
                    } else {
                        ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
                        cout << "H ";
                    }
                } else if (enOndaS) {
                    ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
                    cout << "} ";
                } else if (enOndaP) {
                    ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
                    cout << ") ";
                } else if (i % 2 == 0) {
                    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
                    cout << "= ";
                } else {
                    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_OSCURO);
                    cout << ". ";
                }
            }
            ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
            cout << "|\n";
        }
        cout << "  +----------------------------------------------------------------+\n";
        ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
        cout << "  Leyenda: [H] Intacto  [/] Agrietado  [X] Colapsado  ) Onda P  } Onda S  = Calle\n";

        ConsolaVisual::pausarMs(220);
    }

    ConsolaVisual::ocultarCursor(false);
}

void SimuladorSismo::mostrarRecomendaciones() {
    ConsolaVisual::fijarColor(ConsolaVisual::BLANCO);
    cout << "\n=====================================================================\n";
    cout << "  PLAN DE ACCIÓN Y RECOMENDACIONES DE DEFENSA CIVIL\n";
    cout << "=====================================================================\n";
    if (nivelEvento == 0) {
        ConsolaVisual::fijarColor(ConsolaVisual::VERDE);
        cout << "  * Sin temblor perceptible: Mantenga lista su mochila de emergencia.\n";
    } else if (nivelEvento == 1) {
        ConsolaVisual::fijarColor(ConsolaVisual::CIAN);
        cout << "  * Temblor moderado: Conserve la calma, aléjese de ventanas y objetos sueltos.\n";
    } else if (nivelEvento == 2) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  * Sismo fuerte: Ubíquese en zonas seguras internas (columnas/vigas).\n";
        cout << "  * Revise grietas en muros de " << construcciones[tipoConstruccion].nombre << ".\n";
    } else {
        ConsolaVisual::fijarColor(ConsolaVisual::ROJO);
        cout << "  * TERREMOTO SEVERO: Evacúe de inmediato hacia zonas abiertas lejos de cables.\n";
        cout << "  * El " << suelos[tipoSuelo].nombre << " amplifica réplicas; no reingrese a edificios dañados.\n";
    }
    if (historialReciente == 3) {
        ConsolaVisual::fijarColor(ConsolaVisual::AMARILLO);
        cout << "  * Nota por historial reciente (~" << fixed << setprecision(1) << magnitudPrevia
             << " Mw): Evalúe daños acumulativos en columnas y muros ya fatigados.\n";
    }
    ConsolaVisual::fijarColor(ConsolaVisual::GRIS_CLARO);
}
