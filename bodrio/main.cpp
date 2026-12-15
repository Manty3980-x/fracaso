#include "ConsolaVisual.h"
#include "MenuDesastres.h"
#include <cstdlib>
#include <ctime>

int main() {
    ConsolaVisual::configurarIdiomaConsola();
    srand(static_cast<unsigned int>(time(NULL)));

    MenuDesastres menu;
    menu.iniciar();

    return 0;
}
