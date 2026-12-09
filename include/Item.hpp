#ifndef ITEM_HPP
#define ITEM_HPP
#include <string>

class Item {
private:
    std::string nome, categoria;
    int peso, quantidade;

    // So o Inventario cria itens, depois de validar os dados com dadosValidos.
    Item(const std::string& nome, const std::string& categoria, int peso, int quantidade);
    bool setQuantidade(int quantidade);

    friend class Inventario;
public:
    static bool dadosValidos(const std::string& nome, const std::string& categoria,
                             int peso, int quantidade);
    const std::string& getNome() const;
    const std::string& getCategoria() const;
    int getPeso() const;
    int getQuantidade() const;
    int getPesoTotal() const;
    bool operator<(const Item& outro) const;
};
#endif
