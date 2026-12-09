#include "Personagem.hpp"
#include <cassert>
#include <climits>
#include <stdexcept>
#include <iostream>

static bool rejeitaItem(int peso, int quantidade) {
    try { Item item("Teste", "Teste", peso, quantidade); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

static bool rejeitaQuantidade(Item& item, int quantidade) {
    try { item.setQuantidade(quantidade); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

int main() {
    Personagem p;
    Inventario& inv = p.getInventario();
    assert(p.getNome() == "Aventureiro");
    assert(inv.listar().empty());

    assert(rejeitaItem(0, 1));
    assert(rejeitaItem(1, 0));
    assert(rejeitaItem(-1, 1));
    assert(rejeitaItem(1, -1));
    assert(rejeitaItem(INT_MAX, 2));
    assert(rejeitaItem(INT_MAX, INT_MAX));

    Item limitePeso("PesoMaximo", "Teste", INT_MAX, 1);
    assert(limitePeso.getPesoTotal() == INT_MAX);
    Item limiteQuantidade("QuantidadeMaxima", "Teste", 1, INT_MAX);
    assert(limiteQuantidade.getPesoTotal() == INT_MAX);
    Item ajustavel("Ajustavel", "Teste", 1, 1);
    ajustavel.setQuantidade(INT_MAX);
    assert(ajustavel.getQuantidade() == INT_MAX && ajustavel.getPesoTotal() == INT_MAX);

    Item mutavel("Mutavel", "Teste", 10, 2);
    assert(mutavel.getPesoTotal() == 20);
    assert(rejeitaQuantidade(mutavel, 0));
    assert(mutavel.getQuantidade() == 2 && mutavel.getPesoTotal() == 20);
    assert(rejeitaQuantidade(mutavel, -1));
    assert(mutavel.getQuantidade() == 2 && mutavel.getPesoTotal() == 20);
    assert(rejeitaQuantidade(mutavel, INT_MAX));
    assert(mutavel.getQuantidade() == 2 && mutavel.getPesoTotal() == 20);
    mutavel.setQuantidade(3);
    assert(mutavel.getQuantidade() == 3 && mutavel.getPesoTotal() == 30);
    assert(rejeitaQuantidade(limitePeso, 2));
    assert(limitePeso.getQuantidade() == 1 && limitePeso.getPesoTotal() == INT_MAX);

    Item pesado("A", "Teste", 100, 2);
    Item leve("B", "Teste", 100, 1);
    assert(pesado < leve);
    assert(!(leve < pesado));
    Item empateAlfa("Alfa", "Teste", 100, 2);
    Item empateZeta("Zeta", "Teste", 200, 1);
    assert(empateAlfa < empateZeta);
    assert(!(empateZeta < empateAlfa));
    assert(!(empateAlfa < empateAlfa));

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
