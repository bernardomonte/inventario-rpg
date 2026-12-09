#include "Item.hpp"
Item::Item(const std::string& n, const std::string& c, int p, int q)
    : nome(n), categoria(c), peso(p), quantidade(q) {}
const std::string& Item::getNome() const { return nome; }
const std::string& Item::getCategoria() const { return categoria; }
int Item::getPeso() const { return peso; }
int Item::getQuantidade() const { return quantidade; }
int Item::getPesoTotal() const { return peso * quantidade; }
void Item::setQuantidade(int q) { quantidade = q; }
bool Item::operator<(const Item& outro) const {
    if (getPesoTotal() != outro.getPesoTotal())
        return getPesoTotal() > outro.getPesoTotal();
    return nome < outro.nome;
}
