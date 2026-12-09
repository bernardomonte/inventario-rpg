#include "Personagem.hpp"
#include "Repositorio.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

static const char* ARQUIVO = "teste_persistencia_dados.txt";

static void escrever(const std::string& conteudo) {
    std::ofstream saida(ARQUIVO, std::ios::binary);
    saida << conteudo;
}

static std::string ler() {
    std::ifstream entrada(ARQUIVO, std::ios::binary);
    std::ostringstream conteudo;
    conteudo << entrada.rdbuf();
    return conteudo.str();
}

static bool falhaAoCarregar(const std::string& conteudo, Personagem& destino) {
    escrever(conteudo);
    Repositorio repositorio(ARQUIVO);
    try {
        repositorio.carregar(destino);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

int main() {
    const std::string BOM = "\xEF\xBB\xBF";

    // BOM no inicio, CRLF e linhas vazias depois do cabecalho.
    escrever(BOM + "P;Luna\r\n"
             "I;Pocao;Consumivel;250;2\r\n"
             "\r\n"
             "I;Espada;Arma;1500;1\r\n"
             "\r\n");
    Personagem carregado;
    Repositorio repositorio(ARQUIVO);
    repositorio.carregar(carregado);
    assert(carregado.getNome() == "Luna");
    assert(carregado.getInventario().pesoTotal() == 2000);
    assert(carregado.getInventario().listar().size() == 2);
    assert(carregado.getInventario().categorias().size() == 2);

    // Arquivo vazio, BOM sem cabecalho e linha vazia antes do cabecalho falham.
    Personagem vazio;
    assert(falhaAoCarregar("", vazio));
    assert(falhaAoCarregar(BOM, vazio));
    assert(falhaAoCarregar("\nP;Luna\n", vazio));

    // Registro incompleto, numero malformado e item duplicado continuam invalidos.
    assert(falhaAoCarregar("P;Luna\nI;Pocao;Consumivel;250\n", vazio));
    assert(falhaAoCarregar("P;Luna\nI;Pocao;Consumivel;250abc;1\n", vazio));
    assert(falhaAoCarregar("P;Luna\n\nI;Pocao;Consumivel;250;1\n\nI;Pocao;Consumivel;250;1\n", vazio));

    // Uma falha nao altera o personagem nem o arquivo original.
    Personagem original;
    original.renomear("Original");
    original.getInventario().coletar("Pedra", "Material", 100, 3);
    const std::string nomeAntes = original.getNome();
    const int pesoAntes = original.getInventario().pesoTotal();
    const std::string arquivoInvalido = "P;Luna\nI;Pocao;Consumivel;250abc;1\n";
    assert(falhaAoCarregar(arquivoInvalido, original));
    assert(original.getNome() == nomeAntes);
    assert(original.getInventario().pesoTotal() == pesoAntes);
    assert(original.getInventario().listar().size() == 1);
    assert(original.getInventario().listar()[0].getNome() == "Pedra");
    assert(ler() == arquivoInvalido);

    // Salvar e carregar de novo mantem os dados.
    Repositorio salvarArquivo(ARQUIVO);
    salvarArquivo.salvar(original);
    Personagem recarregado;
    salvarArquivo.carregar(recarregado);
    assert(recarregado.getNome() == "Original");
    assert(recarregado.getInventario().pesoTotal() == pesoAntes);
    assert(recarregado.getInventario().listar().size() == 1);
    assert(recarregado.getInventario().listar()[0].getNome() == "Pedra");

    std::remove(ARQUIVO);
    std::cout << "OK: testes de persistencia\n";
}
