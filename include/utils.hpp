#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>

using namespace std;

void limpiarBuffer();

string leerLinea(const string& prompt);

bool leerDouble(const string& prompt, double& valor);
bool leerInt(const string& prompt, int& valor);
bool leerBool(const string& prompt, bool& valor);

void pausar();

int leerOpcion(int min, int max);

#endif
