#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <string>

std::string formatearHora(int hora24);
int leerEntero(const std::string& mensaje, int minVal, int maxVal);
double leerDecimal(const std::string& mensaje, double minVal, double maxVal);
void esperarEnter();

#endif
