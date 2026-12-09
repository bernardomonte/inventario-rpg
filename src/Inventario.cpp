#include "Inventario.hpp"
#include <algorithm>
#include <limits>
#include <utility>

Inventario::Inventario() : pesoAcumulado(0) {}
Inventario::Inventario(const Inventario& outro)
    : itens(outro.itens), pesoAcumulado(outro.pesoAcumulado) {}
Inventario& Inventario::operator=(const Inventario& outro) {
    if (this != &outro) {
        itens = outro.itens;
        pesoAcumulado = outro.pesoAcumulado;
    }
    return *this;
}
Inventario::Inventario(Inventario&& outro)
    : itens(std::move(outro.itens)), pesoAcumulado(outro.pesoAcumulado) {
    outro.itens.clear();
    outro.pesoAcumulado = 0;
}
Inventario& Inventario::operator=(Inventario&& outro) {
    if (this != &outro) {
        itens = std::move(outro.itens);
        pesoAcumulado = outro.pesoAcumulado;
        outro.itens.clear();
        outro.pesoAcumulado = 0;
    }
    return *this;
}

int Inventario::getCapacidade() const { return 20000; }
int Inventario::pesoTotal() const { return pesoAcumulado; }
bool Inventario::coletar(const std::string& nome, const std::string& categoria,
                         int peso, int quantidade) {
    if (!Item::dadosValidos(nome, categoria, peso, quantidade)) return false;
    // long long evita overflow ao multiplicar dois inteiros digitados.
    if (static_cast<long long>(peso) * quantidade > getCapacidade() - pesoAcumulado) return false;

    std::map<std::string, Item>::iterator it = itens.find(nome);
    if (it == itens.end()) {
        itens.insert(std::make_pair(nome, Item(nome, categoria, peso, quantidade)));
        pesoAcumulado += peso * quantidade;
        return true;
    }
    if (it->second.getPeso() != peso || it->second.getCategoria() != categoria) return false;

    const long long novaQuantidade =
        static_cast<long long>(it->second.getQuantidade()) + quantidade;
    if (novaQuantidade > std::numeric_limits<int>::max()) return false;
    if (!it->second.setQuantidade(static_cast<int>(novaQuantidade))) return false;
    pesoAcumulado += peso * quantidade;
    return true;
}
bool Inventario::retirar(const std::string& nome, int quantidade) {
    if (quantidade <= 0) return false;
    std::map<std::string, Item>::iterator it = itens.find(nome);
    if (it == itens.end() || quantidade > it->second.getQuantidade()) return false;

    const int retirado = it->second.getPeso() * quantidade;
    if (quantidade == it->second.getQuantidade()) {
        itens.erase(it);
    } else {
        if (!it->second.setQuantidade(it->second.getQuantidade() - quantidade)) return false;
    }
    pesoAcumulado -= retirado;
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
