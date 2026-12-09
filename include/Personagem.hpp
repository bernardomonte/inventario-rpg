#ifndef PERSONAGEM_HPP
#define PERSONAGEM_HPP
#include "Inventario.hpp"
#include <string>
class Personagem {
private:
    std::string nome;
    Inventario inventario;
public:
    Personagem();
    const std::string& getNome() const;
    void renomear(const std::string& nome);
    Inventario& getInventario();
    const Inventario& getInventario() const;
};
#endif
