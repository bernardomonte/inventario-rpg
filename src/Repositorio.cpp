#include "Repositorio.hpp"
#include <fstream>
#include <sstream>
#include <cerrno>
#include <stdexcept>
#include <set>

using namespace std;

// getline remove LF, mas em Linux um arquivo Windows pode deixar CR no final.
static void removerCR(string& linha) {
    if (!linha.empty() && linha.back() == '\r') linha.pop_back();
}

// Alguns editores gravam o BOM UTF-8 no inicio do arquivo.
static void removerBOM(string& linha) {
    static const string BOM = "\xEF\xBB\xBF";
    if (linha.compare(0, BOM.size(), BOM) == 0) linha.erase(0, BOM.size());
}
Repositorio::Repositorio(const string& c) : caminho(c) {}

void Repositorio::salvar(const Personagem& personagem) const {
    ofstream saida(caminho.c_str());
    if (!saida.is_open()) throw runtime_error("Nao foi possivel abrir o arquivo para salvar");
    saida << "P;" << personagem.getNome() << '\n';
    for (const Item& item : personagem.getInventario().listar()) {
        saida << "I;" << item.getNome() << ';' << item.getCategoria() << ';'
              << item.getPeso() << ';' << item.getQuantidade() << '\n';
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
    removerCR(linha);
    removerBOM(linha);
    istringstream cabecalho(linha);
    if (!getline(cabecalho, tipo, ';') || tipo != "P" || !getline(cabecalho, nome)) throw runtime_error("Cabecalho invalido");
    temporario.renomear(nome);
    while (getline(entrada, linha)) {
        removerCR(linha);
        if (linha.empty()) continue; // Linhas em branco entre registros sao ignoradas.
        istringstream campos(linha);
        if (!getline(campos, tipo, ';') || tipo != "I" || !getline(campos, nome, ';') ||
            !getline(campos, categoria, ';') || !getline(campos, peso, ';') || !getline(campos, quantidade)) throw runtime_error("Registro invalido");
        if (!nomes.insert(nome).second) throw runtime_error("Item duplicado no arquivo");
        int p, q;
        istringstream valorPeso(peso), valorQuantidade(quantidade);
        char sobra;
        if (!(valorPeso >> p) || (valorPeso >> sobra) ||
            !(valorQuantidade >> q) || (valorQuantidade >> sobra))
            throw runtime_error("Numero invalido no arquivo");
        temporario.getInventario().coletar(nome, categoria, p, q);
    }
    if (entrada.bad()) throw runtime_error("Falha ao ler o arquivo");
    // O personagem so e substituido depois que todo o arquivo foi validado.
    personagem = temporario;
}
