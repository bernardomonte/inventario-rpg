#ifndef TEXTO_HPP
#define TEXTO_HPP
#include <cctype>
#include <cstddef>
#include <string>

// Funcoes pequenas de texto compartilhadas pelas classes do dominio.
// Nesta versao da Unidade 2 elas devolvem bool; nao lancam excecoes.
namespace Texto {
inline bool somenteEspacos(const std::string& texto) {
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(texto[i]))) return false;
    }
    return true;
}

inline bool campoValido(const std::string& texto) {
    if (texto.empty() || somenteEspacos(texto)) return false;
    return texto.find_first_of(";\r\n") == std::string::npos;
}

inline void removerCR(std::string& linha) {
    if (!linha.empty() && linha[linha.size() - 1] == '\r') linha.erase(linha.size() - 1);
}
}
#endif
