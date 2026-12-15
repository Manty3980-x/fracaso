#ifndef SIMULADOR_SISMO_H
#define SIMULADOR_SISMO_H

#include "SimuladorDesastre.h"
#include <string>
#include <vector>

struct DatosSueloSismico {
    std::string nombre;
    std::string descripcion;
    double amplificacion;
};

struct DatosEdificacion {
    std::string nombre;
    std::string descripcion;
    int resistencia;
};

class SimuladorSismo : public SimuladorDesastre {
private:
    DatosSueloSismico suelos[3];
    DatosEdificacion construcciones[3];

    int tipoSuelo;
    int tipoConstruccion;
    double magnitudSimulada;
    double distanciaKm;
    double profundidadKm;

    int historialReciente;
    double magnitudPrevia;
    int porcentajeFatigaPrevia;

    double intensidadSuperficie;
    int intensidadMercalli;
    int nivelEvento;
    std::string diagnostico;

    std::vector<std::vector<int> > saludEdificios;
    std::vector<std::vector<int> > resistenciaInicial;

public:
    SimuladorSismo();
    void pedirDatosUsuario() override;
    void calcularEscenario() override;
    void simularEnMatriz() override;
    void mostrarRecomendaciones() override;
};

#endif
