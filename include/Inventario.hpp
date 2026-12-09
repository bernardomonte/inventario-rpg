#ifndef INVENTARIO_HPP
#define INVENTARIO_HPP
#include "Item.hpp"
#include <map>
#include <set>
#include <string>
#include <vector>

class Inventario {
private:
    std::map<std::string, Item> itens;
    int pesoAcumulado;
public:
    Inventario();
    Inventario(const Inventario& outro);
    Inventario& operator=(const Inventario& outro);
    Inventario(Inventario&& outro);
    Inventario& operator=(Inventario&& outro);
    int getCapacidade() const;
    int pesoTotal() const;
    void coletar(const std::string& nome, const std::string& categoria, int peso, int quantidade);
    void retirar(const std::string& nome, int quantidade);
    std::vector<Item> listar() const;
    std::set<std::string> categorias() const;
};
#endif
