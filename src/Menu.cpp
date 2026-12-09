#include "Menu.hpp"
#include "Personagem.hpp"
#include "Repositorio.hpp"
#include "Texto.hpp"
#include <cctype>
#include <exception>
#include <iomanip>
#include <iostream>
#include <set>
#include <stdexcept>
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

void linha(char caractere) {
    cout << string(LARGURA_TELA, caractere) << "\n";
}

// getline remove o LF, mas um arquivo Windows pode deixar o CR no final.
string lerTexto(const string& pergunta) {
    cout << pergunta << "\n";
    string texto;
    if (!getline(cin, texto)) throw runtime_error("Entrada encerrada");
    Texto::removerCR(texto);
    return texto;
}

int lerNumero(const string& pergunta) {
    string texto = lerTexto(pergunta);
    size_t posicao = 0;
    int numero = 0;
    try {
        numero = stoi(texto, &posicao);
    } catch (const out_of_range&) {
        throw invalid_argument("Numero fora do intervalo permitido");
    } catch (const invalid_argument&) {
        throw invalid_argument("Digite um numero inteiro valido");
    }
    while (posicao < texto.size() && isspace(static_cast<unsigned char>(texto[posicao]))) ++posicao;
    if (posicao != texto.size()) throw invalid_argument("Digite um numero inteiro valido");
    return numero;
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
    for (const Item& item : itens) {
        if (item.getNome().size() > larguraNome) larguraNome = item.getNome().size();
        if (item.getCategoria().size() > larguraCategoria) larguraCategoria = item.getCategoria().size();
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

    for (const Item& item : itens) {
        cout << left << setw(static_cast<int>(larguraNome)) << item.getNome() << " | "
             << setw(static_cast<int>(larguraCategoria)) << item.getCategoria() << " | "
             << right << setw(LARGURA_QTD) << item.getQuantidade() << " | "
             << setw(LARGURA_UNITARIO) << item.getPeso() << " | "
             << setw(LARGURA_TOTAL) << item.getPesoTotal() << "\n";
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
    for (const string& categoria : categorias) cout << " - " << categoria << "\n";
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

void executarMenu(const string& caminhoDados) {
    Personagem personagem;
    Repositorio repositorio(caminhoDados);
    bool podeSalvar = true;
    try {
        repositorio.carregar(personagem);
    } catch (const exception& e) {
        cout << "\nErro ao carregar: " << e.what() << ".\n";
        cout << "AVISO: o arquivo de dados nao sera sobrescrito nesta sessao.\n";
        podeSalvar = false;
    }

    Inventario& inv = personagem.getInventario();
    while (cin) {
        mostrarMenu();
        try {
            int opcao = lerNumero("Opcao:");
            if (opcao == 0) break;
            string nome, categoria;
            int peso, quantidade;
            switch (opcao) {
            case 1:
                nome = lerTexto("Nome do personagem:");
                personagem.renomear(nome);
                cout << "Nome alterado.\n";
                break;
            case 2:
                nome = lerTexto("Nome do item:");
                categoria = lerTexto("Categoria:");
                peso = lerNumero("Peso unitario (g):");
                quantidade = lerNumero("Quantidade:");
                inv.coletar(nome, categoria, peso, quantidade);
                cout << "Item coletado.\n";
                break;
            case 3:
                nome = lerTexto("Nome do item:");
                quantidade = lerNumero("Quantidade:");
                inv.retirar(nome, quantidade);
                cout << "Item retirado.\n";
                break;
            case 4: mostrarItens(inv); break;
            case 5: mostrarCategorias(inv); break;
            case 6: mostrarStatus(personagem); break;
            default: throw invalid_argument("Opcao invalida");
            }
        } catch (const exception& e) {
            if (!cin) break;
            cout << "Erro: " << e.what() << ".\n";
        }
    }

    if (podeSalvar) {
        try {
            repositorio.salvar(personagem);
            cout << "Dados salvos.\n";
        } catch (const exception& e) {
            cout << "Erro ao salvar: " << e.what() << ".\n";
        }
    } else {
        cout << "AVISO: alteracoes desta sessao nao foram salvas.\n";
    }
    cout << "Ate logo!\n";
}
