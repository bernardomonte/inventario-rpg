#include "Repositorio.hpp"
#include <fstream>
#include <sstream>
#include <cerrno>

using namespace std;
Repositorio::Repositorio(const string& c) : caminho(c) {}

bool Repositorio::salvar(const Personagem& personagem) const {
    ofstream saida(caminho.c_str());
    if (!saida.is_open()) return false;
    saida << "P;" << personagem.getNome() << '\n';
    for (const Item& item : personagem.getInventario().listar()) {
        saida << "I;" << item.getNome() << ';' << item.getCategoria() << ';'
              << item.getPeso() << ';' << item.getQuantidade() << '\n';
    }
    saida.close();
    return !saida.fail();
}

bool Repositorio::carregar(Personagem& personagem) const {
    errno = 0;
    ifstream entrada(caminho.c_str());
    if (!entrada.is_open()) return errno == ENOENT;
    Personagem temporario;
    string linha, tipo, nome, categoria, peso, quantidade;
    if (!getline(entrada, linha)) return false;
    istringstream cabecalho(linha);
    if (!getline(cabecalho, tipo, ';') || tipo != "P" || !getline(cabecalho, nome) ||
        !temporario.renomear(nome)) return false;
    while (getline(entrada, linha)) {
        istringstream campos(linha);
        if (!getline(campos, tipo, ';') || tipo != "I" || !getline(campos, nome, ';') ||
            !getline(campos, categoria, ';') || !getline(campos, peso, ';') || !getline(campos, quantidade)) return false;
        int p, q;
        istringstream valorPeso(peso), valorQuantidade(quantidade);
        if (!(valorPeso >> p) || !(valorQuantidade >> q)) return false;
        if (!temporario.getInventario().coletar(nome, categoria, p, q)) return false;
    }
    if (entrada.bad()) return false;
    personagem = temporario;
    return true;
}
