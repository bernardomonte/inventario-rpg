#include "Personagem.hpp"
#include <cassert>
#include <stdexcept>
#include <iostream>

int main() {
    Personagem p;
    Inventario& inv = p.getInventario();
    assert(p.getNome() == "Aventureiro");
    assert(inv.listar().empty());
    inv.coletar("Zeta", "Material", 100, 2);
    inv.coletar("Alfa", "Material", 200, 1);
    assert(inv.listar()[0].getNome() == "Alfa");
    assert(inv.categorias().size() == 1);
    assert(inv.pesoTotal() == 400);
    bool erro = false;
    try { inv.coletar("Alfa", "Outro", 200, 1); }
    catch (const std::invalid_argument&) { erro = true; }
    assert(erro && inv.pesoTotal() == 400);
    erro = false;
    try { inv.retirar("Alfa", 2); }
    catch (const std::invalid_argument&) { erro = true; }
    assert(erro && inv.pesoTotal() == 400);
    inv.retirar("Zeta", 2);
    inv.retirar("Alfa", 1);
    assert(inv.listar().empty() && inv.categorias().empty());
    std::cout << "OK: testes diretos do dominio\n";
}
