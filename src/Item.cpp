#include "Item.hpp"
#include "Texto.hpp"
#include <limits>

Item::Item(const std::string& n, const std::string& c, int p, int q)
    : nome(n), categoria(c), peso(p), quantidade(q) {
    // Pre-condicao: dadosValidos(nome, categoria, peso, quantidade).
}
bool Item::dadosValidos(const std::string& nome, const std::string& categoria,
                        int peso, int quantidade) {
    if (!Texto::campoValido(nome) || !Texto::campoValido(categoria)) return false;
    if (peso <= 0 || quantidade <= 0) return false;
    // long long evita overflow antes de comparar com o maior int.
    return static_cast<long long>(peso) * quantidade <= std::numeric_limits<int>::max();
}
const std::string& Item::getNome() const { return nome; }
const std::string& Item::getCategoria() const { return categoria; }
int Item::getPeso() const { return peso; }
int Item::getQuantidade() const { return quantidade; }
int Item::getPesoTotal() const { return peso * quantidade; }
bool Item::setQuantidade(int q) {
    if (!dadosValidos(nome, categoria, peso, q)) return false;
    quantidade = q;
    return true;
}
bool Item::operator<(const Item& outro) const {
    const int total = getPesoTotal();
    const int totalOutro = outro.getPesoTotal();
    if (total != totalOutro) return total > totalOutro;
    return nome < outro.nome;
}
