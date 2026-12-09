#include "Inventario.hpp"
#include <algorithm>
#include <limits>

int Inventario::getCapacidade() const { return 20000; }
int Inventario::pesoTotal() const {
    int total = 0;
    for (std::map<std::string, Item>::const_iterator it = itens.begin(); it != itens.end(); ++it)
        total += it->second.getPesoTotal();
    return total;
}
bool Inventario::coletar(const std::string& nome, const std::string& categoria,
                         int peso, int quantidade) {
    if (!Item::dadosValidos(nome, categoria, peso, quantidade)) return false;
    // long long evita overflow ao multiplicar dois inteiros digitados.
    if (static_cast<long long>(peso) * quantidade > getCapacidade() - pesoTotal()) return false;

    std::map<std::string, Item>::iterator it = itens.find(nome);
    if (it == itens.end()) {
        itens.insert(std::make_pair(nome, Item(nome, categoria, peso, quantidade)));
        return true;
    }
    if (it->second.getPeso() != peso || it->second.getCategoria() != categoria) return false;

    const long long novaQuantidade =
        static_cast<long long>(it->second.getQuantidade()) + quantidade;
    if (novaQuantidade > std::numeric_limits<int>::max()) return false;
    return it->second.setQuantidade(static_cast<int>(novaQuantidade));
}
bool Inventario::retirar(const std::string& nome, int quantidade) {
    if (quantidade <= 0) return false;
    std::map<std::string, Item>::iterator it = itens.find(nome);
    if (it == itens.end() || quantidade > it->second.getQuantidade()) return false;
    if (quantidade == it->second.getQuantidade()) {
        itens.erase(it);
    } else {
        return it->second.setQuantidade(it->second.getQuantidade() - quantidade);
    }
    return true;
}
std::vector<Item> Inventario::listar() const {
    std::vector<Item> lista;
    for (std::map<std::string, Item>::const_iterator it = itens.begin(); it != itens.end(); ++it)
        lista.push_back(it->second);
    std::sort(lista.begin(), lista.end());
    return lista;
}
std::set<std::string> Inventario::categorias() const {
    std::set<std::string> resultado;
    for (std::map<std::string, Item>::const_iterator it = itens.begin(); it != itens.end(); ++it)
        resultado.insert(it->second.getCategoria());
    return resultado;
}
