#ifndef SIMULADOR_DESASTRE_H
#define SIMULADOR_DESASTRE_H

#include <vector>

class SimuladorDesastre {
protected:
    int filas;
    int columnas;
    std::vector<std::vector<char> > matriz;

public:
    SimuladorDesastre(int f = 12, int c = 30) : filas(f), columnas(c) {
        matriz.assign(filas, std::vector<char>(columnas, ' '));
    }

    virtual void pedirDatosUsuario() = 0;
    virtual void calcularEscenario() = 0;
    virtual void simularEnMatriz() = 0;
    virtual void mostrarRecomendaciones() = 0;
    virtual ~SimuladorDesastre() {}
};

#endif
