#include "Inventario.hpp"
#include <algorithm>
int Inventario::getCapacidade() const { return 20000; }
int Inventario::pesoTotal() const {
    int total = 0;
    for (const auto& par : itens) total += par.second.getPesoTotal();
    return total;
}
bool Inventario::coletar(const std::string& nome, const std::string& categoria, int peso, int quantidade) {
    if (nome.find_first_not_of(" \t\r") == std::string::npos ||
        categoria.find_first_not_of(" \t\r") == std::string::npos || peso <= 0 || quantidade <= 0)
        return false;
    // long long evita overflow ao multiplicar dois inteiros digitados.
    if (static_cast<long long>(peso) * quantidade > getCapacidade() - pesoTotal()) return false;
    auto it = itens.find(nome);
    if (it == itens.end()) {
        itens.insert(std::make_pair(nome, Item(nome, categoria, peso, quantidade)));
    } else {
        if (it->second.getPeso() != peso || it->second.getCategoria() != categoria) return false;
        it->second.setQuantidade(it->second.getQuantidade() + quantidade);
    }
    return true;
}
bool Inventario::retirar(const std::string& nome, int quantidade) {
    auto it = itens.find(nome);
    if (it == itens.end() || quantidade <= 0 || quantidade > it->second.getQuantidade()) return false;
    if (quantidade == it->second.getQuantidade()) itens.erase(it);
    else it->second.setQuantidade(it->second.getQuantidade() - quantidade);
    return true;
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
