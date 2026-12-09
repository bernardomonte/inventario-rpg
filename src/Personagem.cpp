#include "Personagem.hpp"
#include <stdexcept>
Personagem::Personagem() : nome("Aventureiro") {}
const std::string& Personagem::getNome() const { return nome; }
void Personagem::renomear(const std::string& novoNome) {
    if (novoNome.find_first_not_of(" \t\r") == std::string::npos) throw std::invalid_argument("Nome invalido.");
    if (novoNome.find_first_of(";\r\n") != std::string::npos)
        throw std::invalid_argument("Nome nao pode conter ponto e virgula ou quebra de linha.");
    nome = novoNome;
}
Inventario& Personagem::getInventario() { return inventario; }
const Inventario& Personagem::getInventario() const { return inventario; }
