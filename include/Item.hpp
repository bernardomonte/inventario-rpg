#ifndef ITEM_HPP
#define ITEM_HPP
#include <string>

class Item {
private:
    std::string nome, categoria;
    int peso, quantidade;
public:
    Item(const std::string& nome, const std::string& categoria, int peso, int quantidade);
    const std::string& getNome() const;
    const std::string& getCategoria() const;
    int getPeso() const;
    int getQuantidade() const;
    int getPesoTotal() const;
    void setQuantidade(int quantidade);
    bool operator<(const Item& outro) const;
};
#endif
