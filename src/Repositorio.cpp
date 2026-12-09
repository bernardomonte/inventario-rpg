#include "Repositorio.hpp"
#include "Texto.hpp"
#include <cerrno>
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
}

Repositorio::Repositorio(const string& c) : caminho(c) {}

void Repositorio::salvar(const Personagem& personagem) const {
    ofstream saida(caminho.c_str());
    if (!saida.is_open()) throw runtime_error("Nao foi possivel abrir o arquivo para salvar");
    saida << TIPO_PERSONAGEM << SEPARADOR << personagem.getNome() << '\n';
    for (const Item& item : personagem.getInventario().listar()) {
        saida << TIPO_ITEM << SEPARADOR << item.getNome() << SEPARADOR << item.getCategoria()
              << SEPARADOR << item.getPeso() << SEPARADOR << item.getQuantidade() << '\n';
    }
    saida.close();
    if (saida.fail()) throw runtime_error("Falha ao gravar dados");
}

void Repositorio::carregar(Personagem& personagem) const {
    errno = 0;
    ifstream entrada(caminho.c_str());
    if (!entrada.is_open()) {
        if (errno == ENOENT) return;
        throw runtime_error("Nao foi possivel abrir o arquivo de dados");
    }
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
