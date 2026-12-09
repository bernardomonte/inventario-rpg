#include "Inventario.hpp"
#include <algorithm>
#include <stdexcept>
int Inventario::getCapacidade() const { return 20000; }
int Inventario::pesoTotal() const {
    int total = 0;
    for (const auto& par : itens) total += par.second.getPesoTotal();
    return total;
}
void Inventario::coletar(const std::string& nome, const std::string& categoria, int peso, int quantidade) {
    if (nome.find_first_not_of(" \t\r") == std::string::npos ||
        categoria.find_first_not_of(" \t\r") == std::string::npos || peso <= 0 || quantidade <= 0)
        throw std::invalid_argument("Nome, categoria, peso ou quantidade invalida.");
    if (nome.find_first_of(";\r\n") != std::string::npos ||
        categoria.find_first_of(";\r\n") != std::string::npos)
        throw std::invalid_argument("Nome e categoria nao podem conter ponto e virgula ou quebra de linha.");
    // long long evita overflow ao multiplicar dois inteiros digitados.
    if (static_cast<long long>(peso) * quantidade > getCapacidade() - pesoTotal()) throw std::invalid_argument("Limite de peso excedido.");
    auto it = itens.find(nome);
    if (it == itens.end()) {
        itens.insert(std::make_pair(nome, Item(nome, categoria, peso, quantidade)));
    } else {
        if (it->second.getPeso() != peso || it->second.getCategoria() != categoria) throw std::invalid_argument("Item de mesmo nome com categoria ou peso diferente.");
        it->second.setQuantidade(it->second.getQuantidade() + quantidade);
    }
}
void Inventario::retirar(const std::string& nome, int quantidade) {
    auto it = itens.find(nome);
    if (it == itens.end()) throw std::invalid_argument("Item inexistente.");
    if (quantidade <= 0 || quantidade > it->second.getQuantidade())
        throw std::invalid_argument("Quantidade invalida.");
    if (quantidade == it->second.getQuantidade()) itens.erase(it);
    else it->second.setQuantidade(it->second.getQuantidade() - quantidade);
}
std::vector<Item> Inventario::listar() const {
    std::vector<Item> lista;
    for (const auto& par : itens) lista.push_back(par.second);
    std::sort(lista.begin(), lista.end());
    return lista;
}
std::set<std::string> Inventario::categorias() const {
    std::set<std::string> resultado;
    for (const auto& par : itens) resultado.insert(par.second.getCategoria());
    return resultado;
}
