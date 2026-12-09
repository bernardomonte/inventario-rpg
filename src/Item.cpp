#include "Item.hpp"
#include <limits>
#include <stdexcept>

namespace {
void validarPesoEQuantidade(int peso, int quantidade) {
    if (peso <= 0)
        throw std::invalid_argument("Peso deve ser maior que zero");
    if (quantidade <= 0)
        throw std::invalid_argument("Quantidade deve ser maior que zero");
    if (static_cast<long long>(peso) * quantidade > std::numeric_limits<int>::max())
        throw std::invalid_argument("Peso total do item excede o limite de um inteiro");
}
}

Item::Item(const std::string& n, const std::string& c, int p, int q)
    : nome(n), categoria(c), peso(p), quantidade(q) {
    validarPesoEQuantidade(peso, quantidade);
}
const std::string& Item::getNome() const { return nome; }
const std::string& Item::getCategoria() const { return categoria; }
int Item::getPeso() const { return peso; }
int Item::getQuantidade() const { return quantidade; }
int Item::getPesoTotal() const { return peso * quantidade; }
void Item::setQuantidade(int q) {
    validarPesoEQuantidade(peso, q);
    quantidade = q;
}
bool Item::operator<(const Item& outro) const {
    const int total = getPesoTotal();
    const int totalOutro = outro.getPesoTotal();
    if (total != totalOutro) return total > totalOutro;
    return nome < outro.nome;
}
