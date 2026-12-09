#include "Menu.hpp"
#include "Personagem.hpp"
#include <iostream>
void executarMenu() {
    Personagem personagem;
    std::cout << personagem.getNome() << " | " << personagem.getInventario().pesoTotal() << " g\n";
    std::cout << "Capacidade: " << personagem.getInventario().getCapacidade() << " g\n";
}
