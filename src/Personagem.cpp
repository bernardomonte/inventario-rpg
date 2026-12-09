#include "Personagem.hpp"
#include <cctype>
#include <stdexcept>

namespace {
bool somenteEspacos(const std::string& texto) {
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(texto[i]))) return false;
    }
    return true;
}
}

Personagem::Personagem() : nome("Aventureiro") {}
const std::string& Personagem::getNome() const { return nome; }
void Personagem::renomear(const std::string& novoNome) {
    if (somenteEspacos(novoNome))
        throw std::invalid_argument("Nome nao pode ser vazio ou conter apenas espacos");
    if (novoNome.find_first_of(";\r\n") != std::string::npos)
        throw std::invalid_argument("Nome nao pode conter ponto e virgula ou quebra de linha");
    nome = novoNome;
}
Inventario& Personagem::getInventario() { return inventario; }
const Inventario& Personagem::getInventario() const { return inventario; }
