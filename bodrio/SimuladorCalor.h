#ifndef SIMULADOR_CALOR_H
#define SIMULADOR_CALOR_H

#include "SimuladorDesastre.h"
#include <string>

struct PerfilZonaTermica {
    std::string nombre;
    std::string descripcion;
    double uvMaximoRegion;
    double amplitudTermica;
    double bonoBochorno;
};

class SimuladorCalor : public SimuladorDesastre {
private:
    PerfilZonaTermica zonas[3];
    int tipoZona;
    double tempInicial;
    int nubosidadInicial;
    int horaInicio;
    int horasProyeccion;

    double tempMaximaDia;
    double tempMinimaDia;
    double sensacionMaximaDia;
    double uvMaximoDia;
    bool huboDespejeMatinal;
    int categoriaDia;
    std::string diagnosticoGeneral;

    double calcularFactorSolarHora(int hora);
    double calcularCurvaTermica24h(int hora);
    void calcularEstadoHora(int offset, double& tempHora, double& sensacionHora, double& uvHora, int& nubHora);

public:
    SimuladorCalor();
    void pedirDatosUsuario() override;
    void calcularEscenario() override;
    void simularEnMatriz() override;
    void mostrarRecomendaciones() override;
};

#endif
