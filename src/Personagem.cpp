#include "Personagem.hpp"
#include "Texto.hpp"
Personagem::Personagem() : nome("Aventureiro") {}
const std::string& Personagem::getNome() const { return nome; }
bool Personagem::renomear(const std::string& novoNome) {
    if (!Texto::campoValido(novoNome)) return false;
    nome = novoNome;
    return true;
}
Inventario& Personagem::getInventario() { return inventario; }
const Inventario& Personagem::getInventario() const { return inventario; }
