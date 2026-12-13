#ifndef UTIL_H
#define UTIL_H

#include <string>

namespace Util {

std::string moeda(double valor);

long long centavos(double valor);

double arredondar(double valor);

bool mesmoTexto(const std::string& a, const std::string& b);

bool temLetra(const std::string& texto);

}

#endif
