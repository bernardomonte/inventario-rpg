#ifndef REPOSITORIO_HPP
#define REPOSITORIO_HPP
#include "Personagem.hpp"
#include <string>
class Repositorio {
private:
    std::string caminho;
public:
    Repositorio(const std::string& caminho);
    void salvar(const Personagem& personagem) const;
    void carregar(Personagem& personagem) const;
};
#endif
