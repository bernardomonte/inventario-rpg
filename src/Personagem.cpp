#include "Personagem.hpp"
#include "Texto.hpp"

Personagem::Personagem() : nome("Aventureiro") {}
const std::string& Personagem::getNome() const { return nome; }
void Personagem::renomear(const std::string& novoNome) {
    Texto::validarCampo(novoNome, "Nome", "vazio");
    nome = novoNome;
}
Inventario& Personagem::getInventario() { return inventario; }
const Inventario& Personagem::getInventario() const { return inventario; }
