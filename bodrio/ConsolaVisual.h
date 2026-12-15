#ifndef CONSOLA_VISUAL_H
#define CONSOLA_VISUAL_H

class ConsolaVisual {
public:
    enum Color {
        GRIS_CLARO = 7,
        GRIS_OSCURO = 8,
        AZUL = 9,
        VERDE = 10,
        CIAN = 11,
        ROJO = 12,
        AMARILLO = 14,
        BLANCO = 15,
        MARRON = 6
    };

    static void configurarIdiomaConsola();
    static void limpiarPantalla();
    static void moverCursorInicio();
    static void ocultarCursor(bool ocultar);
    static void fijarColor(int color);
    static void pausarMs(int ms);
};

#endif
