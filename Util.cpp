#include "Util.h"

#include <cctype>
#include <cmath>
#include <cstdio>

namespace {

std::string normalizar(const std::string& texto) {
    std::string resultado;
    for (std::size_t i = 0; i < texto.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(texto[i]);

        if (c == 0xC3 && i + 1 < texto.size()) {
            unsigned char d = static_cast<unsigned char>(texto[++i]);
            if (d >= 0xA0)
                d -= 0x20;

            if (d >= 0x80 && d <= 0x84)      resultado += 'a';
            else if (d == 0x87)              resultado += 'c';
            else if (d >= 0x88 && d <= 0x8B) resultado += 'e';
            else if (d >= 0x8C && d <= 0x8F) resultado += 'i';
            else if (d >= 0x92 && d <= 0x96) resultado += 'o';
            else if (d >= 0x99 && d <= 0x9C) resultado += 'u';
            else {
                resultado += static_cast<char>(c);
                resultado += static_cast<char>(d);
            }
        } else {
            resultado += static_cast<char>(std::tolower(c));
        }
    }
    return resultado;
}

}

namespace Util {

std::string moeda(double valor) {
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "R$ %.2f", valor);
    return std::string(buffer);
}

long long centavos(double valor) {
    return static_cast<long long>(std::floor(valor * 100.0 + 0.5));
}

double arredondar(double valor) {
    return centavos(valor) / 100.0;
}

bool mesmoTexto(const std::string& a, const std::string& b) {
    return normalizar(a) == normalizar(b);
}

bool temLetra(const std::string& texto) {
    std::string normalizado = normalizar(texto);
    for (std::size_t i = 0; i < normalizado.size(); ++i)
        if (std::isalpha(static_cast<unsigned char>(normalizado[i])))
            return true;
    return false;
}

}
