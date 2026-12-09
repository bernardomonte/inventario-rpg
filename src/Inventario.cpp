#include "Inventario.hpp"
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
bool somenteEspacos(const std::string& texto) {
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(texto[i]))) return false;
    }
    return true;
}
void validarTexto(const std::string& texto, const std::string& campo, const std::string& vazio) {
    if (somenteEspacos(texto))
        throw std::invalid_argument(campo + " nao pode ser " + vazio + " ou conter apenas espacos");
    if (texto.find_first_of(";\r\n") != std::string::npos)
        throw std::invalid_argument(campo + " nao pode conter ponto e virgula ou quebra de linha");
}
}

int Inventario::getCapacidade() const { return 20000; }
int Inventario::pesoTotal() const {
    int total = 0;
    for (const auto& par : itens) total += par.second.getPesoTotal();
    return total;
}
void Inventario::coletar(const std::string& nome, const std::string& categoria, int peso, int quantidade) {
    validarTexto(nome, "Nome", "vazio");
    validarTexto(categoria, "Categoria", "vazia");
    if (peso <= 0) throw std::invalid_argument("Peso deve ser maior que zero");
    if (quantidade <= 0) throw std::invalid_argument("Quantidade deve ser maior que zero");

    auto it = itens.find(nome);
    if (it != itens.end() && (it->second.getPeso() != peso || it->second.getCategoria() != categoria))
        throw std::invalid_argument("Item de mesmo nome com categoria ou peso diferente");

    // long long evita overflow ao multiplicar dois inteiros digitados.
    if (static_cast<long long>(peso) * quantidade > getCapacidade() - pesoTotal())
        throw std::invalid_argument("Limite de peso excedido");

    if (it == itens.end()) {
        itens.insert(std::make_pair(nome, Item(nome, categoria, peso, quantidade)));
    } else {
        it->second.setQuantidade(it->second.getQuantidade() + quantidade);
    }
}
void Inventario::retirar(const std::string& nome, int quantidade) {
    auto it = itens.find(nome);
    if (it == itens.end()) throw std::invalid_argument("Item inexistente");
    if (quantidade <= 0) throw std::invalid_argument("Quantidade deve ser maior que zero");
    if (quantidade > it->second.getQuantidade())
        throw std::invalid_argument("Quantidade maior que a disponivel no inventario");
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
