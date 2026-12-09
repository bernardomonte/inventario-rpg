#include "Menu.hpp"
#include "Personagem.hpp"
#include "Texto.hpp"
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <set>
#include <string>
#include <vector>

using namespace std;

namespace {
const int LARGURA_TELA = 44;
const int LARGURA_QTD = 5;
const int LARGURA_UNITARIO = 8;
const int LARGURA_TOTAL = 5;
const int LARGURA_ROTULO = 11;
const int LARGURA_PORCENTAGEM = 3;
const int PORCENTAGEM_MAXIMA = 100;
const int SEGMENTOS_BARRA = 20;

const string COLUNA_NOME = "Nome";
const string COLUNA_CATEGORIA = "Categoria";
const string COLUNA_QTD = "Qtd";
const string COLUNA_UNITARIO = "Unitario";
const string COLUNA_TOTAL = "Total";

enum ResultadoNumero { NUMERO_OK, NUMERO_INVALIDO, NUMERO_FORA };

void linha(char caractere) {
    cout << string(LARGURA_TELA, caractere) << "\n";
}

bool lerTexto(const string& pergunta, string& texto) {
    cout << pergunta << "\n";
    if (!getline(cin, texto)) return false;
    // getline remove o LF, mas um arquivo Windows pode deixar o CR no final.
    Texto::removerCR(texto);
    return true;
}

// Converte sem lancar excecoes: a interface apenas informa o erro.
ResultadoNumero converterNumero(const string& texto, int& numero) {
    size_t inicio = 0;
    while (inicio < texto.size() && isspace(static_cast<unsigned char>(texto[inicio]))) ++inicio;
    size_t fim = texto.size();
    while (fim > inicio && isspace(static_cast<unsigned char>(texto[fim - 1]))) --fim;
    if (inicio == fim) return NUMERO_INVALIDO;

    bool negativo = false;
    if (texto[inicio] == '+' || texto[inicio] == '-') {
        negativo = texto[inicio] == '-';
        ++inicio;
    }
    if (inicio == fim) return NUMERO_INVALIDO;

    const long long limite = static_cast<long long>(numeric_limits<int>::max()) + 1;
    long long valor = 0;
    for (size_t i = inicio; i < fim; ++i) {
        if (!isdigit(static_cast<unsigned char>(texto[i]))) return NUMERO_INVALIDO;
        const int digito = texto[i] - '0';
        if (valor > (limite - digito) / 10) return NUMERO_FORA;
        valor = valor * 10 + digito;
    }
    if (negativo) valor = -valor;
    if (valor < numeric_limits<int>::min() || valor > numeric_limits<int>::max())
        return NUMERO_FORA;

    numero = static_cast<int>(valor);
    return NUMERO_OK;
}

bool lerNumero(const string& pergunta, int& numero) {
    string texto;
    if (!lerTexto(pergunta, texto)) return false;

    const ResultadoNumero resultado = converterNumero(texto, numero);
    if (resultado == NUMERO_FORA) {
        cout << "Erro: numero fora do intervalo permitido.\n";
        return false;
    }
    if (resultado == NUMERO_INVALIDO) {
        cout << "Erro: digite um numero inteiro valido.\n";
        return false;
    }
    return true;
}

void mostrarMenu() {
    cout << "\n";
    linha('=');
    cout << " INVENTARIO RPG\n";
    linha('=');
    cout << " 1 - Renomear personagem\n"
         << " 2 - Coletar item\n"
         << " 3 - Retirar item\n"
         << " 4 - Listar itens\n"
         << " 5 - Listar categorias\n"
         << " 6 - Status do personagem\n"
         << " 0 - Sair\n";
    linha('-');
}

void mostrarItens(const Inventario& inventario) {
    vector<Item> itens = inventario.listar();
    cout << "\n";
    linha('-');
    cout << " ITENS (" << itens.size() << ")\n";
    linha('-');
    if (itens.empty()) {
        cout << " Inventario vazio.\n";
        return;
    }

    // As colunas de texto acompanham o maior valor para manter o alinhamento.
    size_t larguraNome = COLUNA_NOME.size();
    size_t larguraCategoria = COLUNA_CATEGORIA.size();
    for (size_t i = 0; i < itens.size(); ++i) {
        if (itens[i].getNome().size() > larguraNome) larguraNome = itens[i].getNome().size();
        if (itens[i].getCategoria().size() > larguraCategoria)
            larguraCategoria = itens[i].getCategoria().size();
    }

    cout << left << setw(static_cast<int>(larguraNome)) << COLUNA_NOME << " | "
         << setw(static_cast<int>(larguraCategoria)) << COLUNA_CATEGORIA << " | "
         << right << setw(LARGURA_QTD) << COLUNA_QTD << " | "
         << setw(LARGURA_UNITARIO) << COLUNA_UNITARIO << " | "
         << setw(LARGURA_TOTAL) << COLUNA_TOTAL << "\n";
    cout << string(larguraNome, '-') << "-+-"
         << string(larguraCategoria, '-') << "-+-"
         << string(LARGURA_QTD, '-') << "-+-"
         << string(LARGURA_UNITARIO, '-') << "-+-"
         << string(LARGURA_TOTAL, '-') << "\n";

    for (size_t i = 0; i < itens.size(); ++i) {
        cout << left << setw(static_cast<int>(larguraNome)) << itens[i].getNome() << " | "
             << setw(static_cast<int>(larguraCategoria)) << itens[i].getCategoria() << " | "
             << right << setw(LARGURA_QTD) << itens[i].getQuantidade() << " | "
             << setw(LARGURA_UNITARIO) << itens[i].getPeso() << " | "
             << setw(LARGURA_TOTAL) << itens[i].getPesoTotal() << "\n";
    }
    cout << " (maior peso total primeiro)\n";
}

void mostrarCategorias(const Inventario& inventario) {
    set<string> categorias = inventario.categorias();
    cout << "\n";
    linha('-');
    cout << " CATEGORIAS (" << categorias.size() << ")\n";
    linha('-');
    if (categorias.empty()) {
        cout << " Nenhuma categoria.\n";
        return;
    }
    for (set<string>::const_iterator it = categorias.begin(); it != categorias.end(); ++it)
        cout << " - " << *it << "\n";
}

void mostrarStatus(const Personagem& personagem) {
    const Inventario& inv = personagem.getInventario();
    const int capacidade = inv.getCapacidade();
    const int total = inv.pesoTotal();
    const int restante = capacidade - total;
    const int porcentagem = total * PORCENTAGEM_MAXIMA / capacidade;
    const int preenchidos = total * SEGMENTOS_BARRA / capacidade;

    cout << "\n";
    linha('-');
    cout << " STATUS DO PERSONAGEM\n";
    linha('-');
    cout << left << setw(LARGURA_ROTULO) << "Personagem" << ": " << personagem.getNome() << "\n"
         << setw(LARGURA_ROTULO) << "Peso" << ": " << total << " / " << capacidade << " g\n"
         << setw(LARGURA_ROTULO) << "Restante" << ": " << restante << " g\n"
         << setw(LARGURA_ROTULO) << "Ocupacao" << ": [";
    for (int i = 0; i < SEGMENTOS_BARRA; ++i) cout << (i < preenchidos ? '#' : '-');
    cout << "] " << right << setw(LARGURA_PORCENTAGEM) << porcentagem << "%\n";
}
}

void executarMenu() {
    Personagem personagem;
    Inventario& inv = personagem.getInventario();

    while (cin) {
        mostrarMenu();
        int opcao;
        if (!lerNumero("Opcao:", opcao)) {
            if (!cin) break;
            continue;
        }
        if (opcao == 0) break;

        string nome, categoria;
        int peso, quantidade;
        switch (opcao) {
        case 1:
            if (!lerTexto("Nome do personagem:", nome)) break;
            if (personagem.renomear(nome)) cout << "Nome alterado.\n";
            else cout << "Erro: nome invalido.\n";
            break;
        case 2:
            if (!lerTexto("Nome do item:", nome) ||
                !lerTexto("Categoria:", categoria) ||
                !lerNumero("Peso unitario (g):", peso) ||
                !lerNumero("Quantidade:", quantidade)) break;
            if (inv.coletar(nome, categoria, peso, quantidade)) cout << "Item coletado.\n";
            else cout << "Erro: dados invalidos, item incompativel ou limite de peso.\n";
            break;
        case 3:
            if (!lerTexto("Nome do item:", nome) ||
                !lerNumero("Quantidade:", quantidade)) break;
            if (inv.retirar(nome, quantidade)) cout << "Item retirado.\n";
            else cout << "Erro: item inexistente ou quantidade invalida.\n";
            break;
        case 4: mostrarItens(inv); break;
        case 5: mostrarCategorias(inv); break;
        case 6: mostrarStatus(personagem); break;
        default: cout << "Erro: opcao invalida.\n";
        }
    }
    cout << "Ate logo!\n";
}
