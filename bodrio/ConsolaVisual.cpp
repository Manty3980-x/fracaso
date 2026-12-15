#include "ConsolaVisual.h"
#include <iostream>
#include <cstdlib>
#include <clocale>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

using namespace std;

void ConsolaVisual::configurarIdiomaConsola() {
    setlocale(LC_ALL, "spanish");
    #ifdef _WIN32
        SetConsoleOutputCP(1252);
        SetConsoleCP(1252);
    #endif
}

void ConsolaVisual::limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void ConsolaVisual::moverCursorInicio() {
    #ifdef _WIN32
        COORD coord;
        coord.X = 0;
        coord.Y = 0;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    #else
        cout << "\033[H";
    #endif
}

void ConsolaVisual::ocultarCursor(bool ocultar) {
    #ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hOut, &cursorInfo);
        cursorInfo.bVisible = !ocultar;
        SetConsoleCursorInfo(hOut, &cursorInfo);
    #endif
}

void ConsolaVisual::fijarColor(int color) {
    #ifdef _WIN32
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    #endif
}

void ConsolaVisual::pausarMs(int ms) {
    #ifdef _WIN32
        Sleep(ms);
    #else
        usleep(ms * 1000);
    #endif
}
