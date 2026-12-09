#ifndef REPOSITORIO_HPP
#define REPOSITORIO_HPP
#include "Personagem.hpp"
#include <string>
class Repositorio {
private:
    std::string caminho;
public:
    Repositorio(const std::string& caminho);
    bool salvar(const Personagem& personagem) const;
    bool carregar(Personagem& personagem) const;
};
#endif
