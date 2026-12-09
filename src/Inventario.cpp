#include "Inventario.hpp"
#include "Texto.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {
const int CAPACIDADE_MAXIMA = 20000;
}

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

// Depois da movimentacao, a origem fica vazia e com peso zero para manter
// o acumulado coerente mesmo se alguem consultar o objeto movido.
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

int Inventario::getCapacidade() const { return CAPACIDADE_MAXIMA; }
int Inventario::pesoTotal() const { return pesoAcumulado; }
void Inventario::coletar(const std::string& nome, const std::string& categoria, int peso, int quantidade) {
    Texto::validarCampo(nome, "Nome", "vazio");
    Texto::validarCampo(categoria, "Categoria", "vazia");
    if (peso <= 0) throw std::invalid_argument("Peso deve ser maior que zero");
    if (quantidade <= 0) throw std::invalid_argument("Quantidade deve ser maior que zero");

    auto it = itens.find(nome);
    if (it != itens.end() && (it->second.getPeso() != peso || it->second.getCategoria() != categoria))
        throw std::invalid_argument("Item de mesmo nome com categoria ou peso diferente");

    // long long evita overflow ao multiplicar dois inteiros digitados.
    const long long adicionado = static_cast<long long>(peso) * quantidade;
    if (adicionado > getCapacidade() - pesoAcumulado)
        throw std::invalid_argument("Limite de peso excedido");

    if (it == itens.end()) {
        itens.insert(std::make_pair(nome, Item(nome, categoria, peso, quantidade)));
    } else {
        it->second.setQuantidade(it->second.getQuantidade() + quantidade);
    }
    // So atualiza o acumulado depois que a alteracao no mapa deu certo.
    pesoAcumulado += static_cast<int>(adicionado);
}
void Inventario::retirar(const std::string& nome, int quantidade) {
    auto it = itens.find(nome);
    if (it == itens.end()) throw std::invalid_argument("Item inexistente");
    if (quantidade <= 0) throw std::invalid_argument("Quantidade deve ser maior que zero");
    if (quantidade > it->second.getQuantidade())
        throw std::invalid_argument("Quantidade maior que a disponivel no inventario");
    const int removido = it->second.getPeso() * quantidade;
    if (quantidade == it->second.getQuantidade()) itens.erase(it);
    else it->second.setQuantidade(it->second.getQuantidade() - quantidade);
    pesoAcumulado -= removido;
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
