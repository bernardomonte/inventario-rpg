#include "Menu.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

namespace {
void exigir(bool condicao, const char* mensagem) {
    if (!condicao) {
        std::cerr << "FALHA: " << mensagem << "\n";
        std::exit(EXIT_FAILURE);
    }
}

void exigirContem(const std::string& saida, const std::string& trecho, const char* contexto) {
    if (saida.find(trecho) == std::string::npos) {
        std::cerr << "FALHA: " << contexto << ": trecho nao encontrado: " << trecho << "\n";
        std::exit(EXIT_FAILURE);
    }
}

void exigirNaoContem(const std::string& saida, const std::string& trecho, const char* contexto) {
    if (saida.find(trecho) != std::string::npos) {
        std::cerr << "FALHA: " << contexto << ": trecho inesperado: " << trecho << "\n";
        std::exit(EXIT_FAILURE);
    }
}

std::string executar(const std::string& entrada) {
    std::istringstream entradaStream(entrada);
    std::ostringstream saidaStream;
    std::streambuf* cinAntigo = std::cin.rdbuf(entradaStream.rdbuf());
    std::streambuf* coutAntigo = std::cout.rdbuf(saidaStream.rdbuf());

    executarMenu();

    std::cin.rdbuf(cinAntigo);
    std::cout.rdbuf(coutAntigo);
    std::cin.clear();
    return saidaStream.str();
}
}

int main() {
    std::string saida = executar("0\n");
    exigirContem(saida, "INVENTARIO RPG", "menu principal");
    exigirContem(saida, "Ate logo!", "saida normal");
    exigirNaoContem(saida, "Dados salvos", "Unidade 2 sem gravacao");
    exigirNaoContem(saida, "dados.txt", "Unidade 2 sem arquivo de dados");

    saida = executar("1\nLuna\n2\nPocao\nConsumivel\n250\n2\n4\n5\n6\n0\n");
    exigirContem(saida, "Nome alterado.", "renomear");
    exigirContem(saida, "Item coletado.", "coletar");
    exigirContem(saida, "ITENS (1)", "listagem com um item");
    exigirContem(saida, "Pocao", "nome do item na listagem");
    exigirContem(saida, "CATEGORIAS (1)", "listagem de categorias");
    exigirContem(saida, " - Consumivel", "categoria listada");
    exigirContem(saida, "Personagem : Luna", "status com nome");
    exigirContem(saida, "500 / 20000", "status com peso");
    exigirContem(saida, "Ate logo!", "saida apos o fluxo normal");

    saida = executar("2\nPocao\nConsumivel\n250\n2\n2\nPocao\nConsumivel\n250\n1\n4\n6\n0\n");
    exigirContem(saida, "ITENS (1)", "empilhamento mantem um item");
    exigirContem(saida, "750 / 20000", "peso empilhado");

    saida = executar("2\nAlfa\nMaterial\n200\n1\n2\nAlfa\nOutro\n200\n1\n0\n");
    exigirContem(saida, "Erro: dados invalidos, item incompativel ou limite de peso.",
                 "categoria incompativel");

    saida = executar("2\nMochila\nEquipamento\n20000\n1\n2\nPedra\nMaterial\n1\n1\n6\n0\n");
    exigirContem(saida, "20000 / 20000", "capacidade cheia");
    exigirContem(saida, "100%", "ocupacao cheia");
    exigirContem(saida, "Erro: dados invalidos, item incompativel ou limite de peso.",
                 "limite excedido");

    saida = executar("abc\n0\n");
    exigirContem(saida, "Erro: digite um numero inteiro valido.", "texto no lugar de numero");

    saida = executar("999999999999999999999\n0\n");
    exigirContem(saida, "Erro: numero fora do intervalo permitido.", "numero fora do intervalo");

    saida = executar("9\n0\n");
    exigirContem(saida, "Erro: opcao invalida.", "opcao inexistente");

    saida = executar("1\n\n0\n");
    exigirContem(saida, "Erro: nome invalido.", "nome vazio");

    saida = executar("1\nLu;na\n0\n");
    exigirContem(saida, "Erro: nome invalido.", "nome com separador");

    saida = executar("2\nPocao\nConsumivel\n250abc\n0\n");
    exigirContem(saida, "Erro: digite um numero inteiro valido.", "peso com sobra");

    saida = executar("2\nPocao\nConsumivel\n-1\n1\n0\n");
    exigirContem(saida, "Erro: dados invalidos, item incompativel ou limite de peso.",
                 "peso negativo");

    saida = executar("3\nPocao\n-1\n0\n");
    exigirContem(saida, "Erro: item inexistente ou quantidade invalida.", "retirada negativa");

    saida = executar("4\n5\n6\n0\n");
    exigirContem(saida, "Inventario vazio.", "lista vazia");
    exigirContem(saida, "Nenhuma categoria.", "categorias vazias");
    exigirContem(saida, "0 / 20000", "status vazio");

    saida = executar("1\r\nLuna\r\n4\r\n6\r\n0\r\n");
    exigirContem(saida, "Personagem : Luna", "nome com CRLF");
    exigir(saida.find('\r') == std::string::npos, "nenhum CR residual na saida");

    saida = executar("");
    exigirContem(saida, "Ate logo!", "EOF imediato");
    exigirNaoContem(saida, "Erro", "EOF imediato sem erro");

    saida = executar("2\nPocao\nConsumivel\n250\n");
    exigirContem(saida, "Ate logo!", "EOF no meio da coleta");
    exigirNaoContem(saida, "Erro", "EOF no meio sem erro");

    saida = executar("0");
    exigirContem(saida, "Ate logo!", "opcao 0 sem quebra de linha final");

    std::cout << "OK: testes da interface da Unidade 2\n";
    return 0;
}
