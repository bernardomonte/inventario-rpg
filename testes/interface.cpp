#include "Menu.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

static const char* ARQUIVO = "teste_interface_dados.txt";
static const std::string TEMPORARIO = std::string(ARQUIVO) + ".tmp";
static const std::string BACKUP = std::string(ARQUIVO) + ".bak";

static void limparArquivos() {
    std::remove(ARQUIVO);
    std::remove(TEMPORARIO.c_str());
    std::remove(BACKUP.c_str());
}

static bool contem(const std::string& texto, const std::string& trecho) {
    return texto.find(trecho) != std::string::npos;
}

static int contar(const std::string& texto, const std::string& trecho) {
    int total = 0;
    std::string::size_type posicao = 0;
    while ((posicao = texto.find(trecho, posicao)) != std::string::npos) {
        ++total;
        posicao += trecho.size();
    }
    return total;
}

static std::string executar(const std::string& entrada, const std::string& arquivoInicial = "") {
    limparArquivos();
    if (!arquivoInicial.empty()) {
        std::ofstream arquivo(ARQUIVO);
        arquivo << arquivoInicial;
    }

    std::istringstream entradaStream(entrada);
    std::ostringstream saidaStream;
    std::streambuf* cinAntigo = std::cin.rdbuf(entradaStream.rdbuf());
    std::streambuf* coutAntigo = std::cout.rdbuf(saidaStream.rdbuf());
    std::cin.clear();

    executarMenu(ARQUIVO);

    std::cin.rdbuf(cinAntigo);
    std::cout.rdbuf(coutAntigo);
    std::cin.clear();
    limparArquivos();
    return saidaStream.str();
}

int main() {
    // Entrada CRLF: o CR nao pode sobrar no nome nem na categoria.
    std::string saida = executar("2\r\nPocao\r\nConsumivel\r\n250\r\n1\r\n4\r\n0\r\n");
    assert(contem(saida, "INVENTARIO RPG"));
    assert(contem(saida, "Pocao"));
    assert(contem(saida, "Consumivel"));
    assert(!contem(saida, "Pocao\r"));
    assert(contem(saida, "Dados salvos."));
    assert(!contem(saida, ".."));

    // Texto vazio em nome e categoria.
    saida = executar("2\n\nMaterial\n10\n1\n0\n");
    assert(contem(saida, "Erro: Nome nao pode ser vazio ou conter apenas espacos."));
    saida = executar("2\nPedra\n\n10\n1\n0\n");
    assert(contem(saida, "Erro: Categoria nao pode ser vazia ou conter apenas espacos."));

    // Numero vazio, texto no lugar de numero e numero fora do intervalo.
    saida = executar("2\nPedra\nMaterial\n\n0\n");
    assert(contem(saida, "Erro: Digite um numero inteiro valido."));
    saida = executar("abc\n0\n");
    assert(contem(saida, "Erro: Digite um numero inteiro valido."));
    saida = executar("99999999999999999999\n0\n");
    assert(contem(saida, "Erro: Numero fora do intervalo permitido."));

    // Opcao inexistente e pontuacao sem duplicacao.
    saida = executar("99\n0\n");
    assert(contem(saida, "Erro: Opcao invalida."));
    assert(!contem(saida, ".."));

    // EOF sem a opcao 0 encerra sem mensagem de erro.
    saida = executar("6\n");
    assert(contem(saida, "STATUS DO PERSONAGEM"));
    assert(contem(saida, "Ate logo!"));
    assert(!contem(saida, "Entrada encerrada"));

    // Indicador de capacidade.
    saida = executar("2\nPocao\nConsumivel\n250\n1\n6\n0\n");
    assert(contem(saida, "Ocupacao"));
    assert(contem(saida, "250 / 20000 g"));
    assert(contem(saida, "1%"));

    // Nome extenso mantem as colunas alinhadas.
    saida = executar("2\nNomeMuitoLongoDeItem\nCategoria\n10\n1\n4\n0\n");
    assert(contem(saida, "NomeMuitoLongoDeItem | Categoria"));
    assert(contem(saida, "Unitario"));

    // Arquivo invalido: uma unica pontuacao e aviso sem repeticao por iteracao.
    saida = executar("0\n", "P;Luna\nI;Pocao;Consumivel;abc;1\n");
    assert(contem(saida, "Erro ao carregar: Numero invalido no arquivo."));
    assert(!contem(saida, ".."));
    assert(contar(saida, "AVISO:") == 2);

    saida = executar("4\n5\n6\n0\n", "P;Luna\nI;Pocao;Consumivel;abc;1\n");
    assert(contar(saida, "AVISO:") == 2);

    std::cout << "OK: testes da interface\n";
}
