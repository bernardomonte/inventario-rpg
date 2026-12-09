#include "Repositorio.hpp"
#include "Texto.hpp"
#include <cerrno>
#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

namespace {
const string TIPO_PERSONAGEM = "P";
const string TIPO_ITEM = "I";
const char SEPARADOR = ';';

string caminhoTemporario(const string& caminho) { return caminho + ".tmp"; }
string caminhoBackup(const string& caminho) { return caminho + ".bak"; }

// Alguns editores gravam o BOM UTF-8 no inicio do arquivo.
void removerBOM(string& linha) {
    const string BOM = "\xEF\xBB\xBF";
    if (linha.compare(0, BOM.size(), BOM) == 0) linha.erase(0, BOM.size());
}

int lerInteiro(const string& texto) {
    istringstream valor(texto);
    int numero = 0;
    char sobra = 0;
    if (!(valor >> numero) || (valor >> sobra))
        throw runtime_error("Numero invalido no arquivo");
    return numero;
}

// Retorna true tambem quando o caminho existe mas nao pode ser aberto.
bool existe(const string& caminho) {
    errno = 0;
    ifstream entrada(caminho.c_str(), ios::binary);
    if (entrada.is_open()) return true;
    if (errno == ENOENT) return false;
    return true;
}

void removerSeExistir(const string& caminho) {
    errno = 0;
    if (std::remove(caminho.c_str()) == 0) return;
    if (errno == ENOENT) return;
    throw runtime_error("Nao foi possivel remover arquivo temporario ou backup");
}

void gravarArquivo(const string& destino, const Personagem& personagem) {
    ofstream saida(destino.c_str(), ios::binary | ios::trunc);
    if (!saida.is_open()) throw runtime_error("Nao foi possivel abrir o arquivo temporario para salvar");
    saida << TIPO_PERSONAGEM << SEPARADOR << personagem.getNome() << '\n';
    for (const Item& item : personagem.getInventario().listar()) {
        saida << TIPO_ITEM << SEPARADOR << item.getNome() << SEPARADOR << item.getCategoria()
              << SEPARADOR << item.getPeso() << SEPARADOR << item.getQuantidade() << '\n';
    }
    saida.flush();
    if (!saida) throw runtime_error("Falha ao gravar dados no arquivo temporario");
    saida.close();
    if (saida.fail()) throw runtime_error("Falha ao fechar o arquivo temporario");
}

void carregarArquivo(const string& origem, Personagem& personagem) {
    ifstream entrada(origem.c_str(), ios::binary);
    if (!entrada.is_open()) throw runtime_error("Nao foi possivel abrir o arquivo de dados");
    Personagem temporario;
    set<string> nomes; // Um registro por item no arquivo.
    string linha, tipo, nome, categoria, peso, quantidade;
    if (!getline(entrada, linha)) throw runtime_error("Arquivo vazio ou ilegivel");
    Texto::removerCR(linha);
    removerBOM(linha);
    istringstream cabecalho(linha);
    if (!getline(cabecalho, tipo, SEPARADOR) || tipo != TIPO_PERSONAGEM || !getline(cabecalho, nome)) throw runtime_error("Cabecalho invalido");
    temporario.renomear(nome);
    while (getline(entrada, linha)) {
        Texto::removerCR(linha);
        if (linha.empty()) continue; // Linhas em branco entre registros sao ignoradas.
        istringstream campos(linha);
        if (!getline(campos, tipo, SEPARADOR) || tipo != TIPO_ITEM || !getline(campos, nome, SEPARADOR) ||
            !getline(campos, categoria, SEPARADOR) || !getline(campos, peso, SEPARADOR) || !getline(campos, quantidade)) throw runtime_error("Registro invalido");
        if (!nomes.insert(nome).second) throw runtime_error("Item duplicado no arquivo");
        const int p = lerInteiro(peso);
        const int q = lerInteiro(quantidade);
        temporario.getInventario().coletar(nome, categoria, p, q);
    }
    if (entrada.bad()) throw runtime_error("Falha ao ler o arquivo");
    // O personagem so e substituido depois que todo o arquivo foi validado.
    personagem = temporario;
}
}

Repositorio::Repositorio(const string& c) : caminho(c) {}

void Repositorio::salvar(const Personagem& personagem) const {
    const string temporario = caminhoTemporario(caminho);
    const string backup = caminhoBackup(caminho);
    const bool principalExiste = existe(caminho);

    // Um temporario antigo nao e fonte confiavel; pode ser sobrescrito.
    removerSeExistir(temporario);
    gravarArquivo(temporario, personagem);

    // Confere se o arquivo gravado pode ser lido antes de tocar no principal.
    Personagem conferencia;
    carregarArquivo(temporario, conferencia);

    if (principalExiste) {
        removerSeExistir(backup);
        // No Windows, rename nao substitui um destino existente. Por isso o
        // backup antigo e removido e o principal e movido antes.
        if (std::rename(caminho.c_str(), backup.c_str()) != 0)
            throw runtime_error("Falha ao criar o backup do arquivo de dados");
    }

    if (std::rename(temporario.c_str(), caminho.c_str()) != 0) {
        if (principalExiste) {
            if (std::rename(backup.c_str(), caminho.c_str()) != 0)
                throw runtime_error("Falha ao substituir o arquivo de dados e ao restaurar o backup");
        }
        throw runtime_error("Falha ao substituir o arquivo de dados");
    }
}

void Repositorio::carregar(Personagem& personagem) const {
    errno = 0;
    ifstream principal(caminho.c_str(), ios::binary);
    if (principal.is_open()) {
        principal.close();
        Personagem temporario;
        carregarArquivo(caminho, temporario);
        personagem = temporario;
        return;
    }
    if (errno != ENOENT) throw runtime_error("Nao foi possivel abrir o arquivo de dados");

    // Principal ausente: tenta o backup antes de comecar um inventario vazio.
    const string backup = caminhoBackup(caminho);
    errno = 0;
    ifstream entradaBackup(backup.c_str(), ios::binary);
    if (!entradaBackup.is_open()) {
        if (errno == ENOENT) return;
        throw runtime_error("Nao foi possivel abrir o arquivo de backup");
    }
    entradaBackup.close();

    Personagem recuperado;
    carregarArquivo(backup, recuperado);
    personagem = recuperado;
    // A restauracao usa rename para nao deixar um principal parcialmente escrito.
    if (std::rename(backup.c_str(), caminho.c_str()) != 0)
        throw runtime_error("Nao foi possivel restaurar o arquivo principal a partir do backup");
}
