#ifndef TEXTO_HPP
#define TEXTO_HPP
#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>

namespace Texto {
inline bool somenteEspacos(const std::string& texto) {
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(texto[i]))) return false;
    }
    return true;
}

inline void validarCampo(const std::string& texto, const std::string& campo,
                         const std::string& vazio) {
    if (somenteEspacos(texto))
        throw std::invalid_argument(campo + " nao pode ser " + vazio + " ou conter apenas espacos");
    if (texto.find_first_of(";\r\n") != std::string::npos)
        throw std::invalid_argument(campo + " nao pode conter ponto e virgula ou quebra de linha");
}

inline void removerCR(std::string& linha) {
    if (!linha.empty() && linha[linha.size() - 1] == '\r') linha.erase(linha.size() - 1);
}
}
#endif
