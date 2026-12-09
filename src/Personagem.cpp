#include "Personagem.hpp"
Personagem::Personagem() : nome("Aventureiro") {}
const std::string& Personagem::getNome() const { return nome; }
bool Personagem::renomear(const std::string& novoNome) {
    if (novoNome.find_first_not_of(" \t\r") == std::string::npos) return false;
    nome = novoNome;
    return true;
}
Inventario& Personagem::getInventario() { return inventario; }
const Inventario& Personagem::getInventario() const { return inventario; }
