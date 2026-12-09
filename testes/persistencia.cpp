#include "Personagem.hpp"
#include "Repositorio.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

static const std::string ARQUIVO = "teste_persistencia_dados.txt";
static const std::string TEMPORARIO = ARQUIVO + ".tmp";
static const std::string BACKUP = ARQUIVO + ".bak";

static void escrever(const std::string& caminho, const std::string& conteudo) {
    std::ofstream saida(caminho.c_str(), std::ios::binary | std::ios::trunc);
    assert(saida.is_open());
    saida << conteudo;
    saida.close();
    assert(!saida.fail());
}

static std::string ler(const std::string& caminho) {
    std::ifstream entrada(caminho.c_str(), std::ios::binary);
    std::ostringstream conteudo;
    conteudo << entrada.rdbuf();
    return conteudo.str();
}

static bool existe(const std::string& caminho) {
    std::ifstream entrada(caminho.c_str(), std::ios::binary);
    return entrada.is_open();
}

static void remover(const std::string& caminho) {
    std::remove(caminho.c_str());
}

static void limpar() {
    remover(ARQUIVO);
    remover(TEMPORARIO);
    remover(BACKUP);
}

static bool falhaAoCarregar(const std::string& caminho, Personagem& destino) {
    Repositorio repositorio(caminho);
    try {
        repositorio.carregar(destino);
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

static bool falhaAoSalvar(const std::string& caminho, const Personagem& personagem) {
    Repositorio repositorio(caminho);
    try {
        repositorio.salvar(personagem);
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

int main() {
    const std::string BOM = "\xEF\xBB\xBF";
    limpar();

    // Arquivo antigo: BOM, CRLF e linhas vazias depois do cabecalho.
    escrever(ARQUIVO, BOM + "P;Luna\r\n"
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
    escrever(ARQUIVO, "");
    assert(falhaAoCarregar(ARQUIVO, vazio));
    escrever(ARQUIVO, BOM);
    assert(falhaAoCarregar(ARQUIVO, vazio));
    escrever(ARQUIVO, "\nP;Luna\n");
    assert(falhaAoCarregar(ARQUIVO, vazio));

    // Registro incompleto, numero malformado e item duplicado continuam invalidos.
    escrever(ARQUIVO, "P;Luna\nI;Pocao;Consumivel;250\n");
    assert(falhaAoCarregar(ARQUIVO, vazio));
    escrever(ARQUIVO, "P;Luna\nI;Pocao;Consumivel;250abc;1\n");
    assert(falhaAoCarregar(ARQUIVO, vazio));
    escrever(ARQUIVO, "P;Luna\n\nI;Pocao;Consumivel;250;1\n\nI;Pocao;Consumivel;250;1\n");
    assert(falhaAoCarregar(ARQUIVO, vazio));

    // Uma falha nao altera o personagem nem o arquivo original.
    Personagem original;
    original.renomear("Original");
    original.getInventario().coletar("Pedra", "Material", 100, 3);
    const std::string nomeAntes = original.getNome();
    const int pesoAntes = original.getInventario().pesoTotal();
    const std::string arquivoInvalido = "P;Luna\nI;Pocao;Consumivel;250abc;1\n";
    escrever(ARQUIVO, arquivoInvalido);
    assert(falhaAoCarregar(ARQUIVO, original));
    assert(original.getNome() == nomeAntes);
    assert(original.getInventario().pesoTotal() == pesoAntes);
    assert(original.getInventario().listar().size() == 1);
    assert(original.getInventario().listar()[0].getNome() == "Pedra");
    assert(ler(ARQUIVO) == arquivoInvalido);

    // Primeira gravacao: nao existe versao anterior, portanto nao ha backup.
    limpar();
    Personagem luna;
    luna.renomear("Luna");
    luna.getInventario().coletar("Pocao", "Consumivel", 250, 2);
    Repositorio dados(ARQUIVO);
    dados.salvar(luna);
    assert(existe(ARQUIVO));
    assert(!existe(TEMPORARIO));
    assert(!existe(BACKUP));
    Personagem primeiraLeitura;
    dados.carregar(primeiraLeitura);
    assert(primeiraLeitura.getNome() == "Luna");
    assert(primeiraLeitura.getInventario().pesoTotal() == 500);

    // Segunda gravacao: o principal anterior vira backup.
    const std::string conteudoPrincipal = ler(ARQUIVO);
    luna.renomear("Luna Nova");
    luna.getInventario().coletar("Espada", "Arma", 1500, 1);
    dados.salvar(luna);
    assert(ler(BACKUP) == conteudoPrincipal);
    assert(ler(ARQUIVO) != conteudoPrincipal);
    assert(!existe(TEMPORARIO));
    Personagem atual;
    dados.carregar(atual);
    assert(atual.getNome() == "Luna Nova");
    assert(atual.getInventario().pesoTotal() == 2000);

    // Recuperacao: principal ausente e backup valido.
    remover(ARQUIVO);
    Personagem recuperado;
    dados.carregar(recuperado);
    assert(recuperado.getNome() == "Luna");
    assert(recuperado.getInventario().pesoTotal() == 500);
    assert(existe(ARQUIVO));
    assert(!existe(BACKUP));
    assert(ler(ARQUIVO) == conteudoPrincipal);

    // Principal corrompido nao e sobrescrito silenciosamente.
    limpar();
    const std::string corrompido = "P;Luna\nI;Pocao;Consumivel;250abc;1\n";
    const std::string backupValido = "P;Luna\nI;Pocao;Consumivel;250;1\n";
    escrever(ARQUIVO, corrompido);
    escrever(BACKUP, backupValido);
    Personagem intocado;
    intocado.renomear("Intocado");
    intocado.getInventario().coletar("Pedra", "Material", 100, 1);
    assert(falhaAoCarregar(ARQUIVO, intocado));
    assert(ler(ARQUIVO) == corrompido);
    assert(ler(BACKUP) == backupValido);
    assert(intocado.getNome() == "Intocado");
    assert(intocado.getInventario().pesoTotal() == 100);

    // Principal corrompido sem backup tambem e preservado.
    remover(BACKUP);
    assert(falhaAoCarregar(ARQUIVO, intocado));
    assert(ler(ARQUIVO) == corrompido);
    assert(intocado.getNome() == "Intocado");

    // Backup corrompido com principal ausente.
    remover(ARQUIVO);
    escrever(BACKUP, corrompido);
    assert(falhaAoCarregar(ARQUIVO, intocado));
    assert(ler(BACKUP) == corrompido);
    assert(intocado.getNome() == "Intocado");

    // Sem principal nem backup: mantem o personagem recebido.
    remover(BACKUP);
    Personagem padrao;
    Repositorio semArquivo(ARQUIVO);
    semArquivo.carregar(padrao);
    assert(padrao.getNome() == "Aventureiro");
    assert(padrao.getInventario().pesoTotal() == 0);

    // Arquivo so com cabecalho: inventario vazio valido. Um truncamento em
    // fronteira de linha nao e detectavel pelo formato, entao nao falha.
    escrever(ARQUIVO, "P;Luna\n");
    Personagem soCabecalho;
    dados.carregar(soCabecalho);
    assert(soCabecalho.getNome() == "Luna");
    assert(soCabecalho.getInventario().listar().empty());

    // Truncamento no meio de um registro e detectado.
    escrever(ARQUIVO, "P;Luna\nI;Espada;Arma;150");
    assert(falhaAoCarregar(ARQUIVO, intocado));

    // Falha de abertura/gravacao em pasta inexistente nao cria arquivos.
    limpar();
    const std::string pastaAusente = "pasta_inexistente_teste/dados.txt";
    assert(falhaAoSalvar(pastaAusente, luna));
    assert(!existe(pastaAusente));
    assert(!existe(pastaAusente + ".tmp"));
    assert(!existe(pastaAusente + ".bak"));

#ifdef _WIN32
    // No Windows nao e possivel renomear um arquivo aberto. A gravacao falha
    // antes de trocar o principal, e os dados anteriores continuam intactos.
    limpar();
    dados.salvar(luna);
    const std::string antesDaFalha = ler(ARQUIVO);
    {
        std::ifstream bloqueio(ARQUIVO.c_str(), std::ios::binary);
        assert(bloqueio.is_open());
        assert(falhaAoSalvar(ARQUIVO, luna));
        assert(ler(ARQUIVO) == antesDaFalha);
    }
    // O temporario pode sobrar apos a falha; a proxima gravacao o descarta.
    dados.salvar(luna);
    assert(!existe(TEMPORARIO));
    assert(existe(BACKUP));
    assert(ler(BACKUP) == antesDaFalha);
#endif

    limpar();
    std::cout << "OK: testes de persistencia\n";
}
