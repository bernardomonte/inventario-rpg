#include "Menu.hpp"
#include "Personagem.hpp"
#include "Repositorio.hpp"
#include <iostream>
#include <stdexcept>
#include <cctype>

using namespace std;

static string lerTexto(const string& pergunta) {
    cout << pergunta << "\n";
    string texto;
    if (!getline(cin, texto)) throw runtime_error("Entrada encerrada.");
    return texto;
}
static int lerNumero(const string& pergunta) {
    string texto = lerTexto(pergunta);
    size_t posicao;
    int numero;
    try {
        numero = stoi(texto, &posicao);
    } catch (const exception&) {
        throw invalid_argument("Digite um numero inteiro valido.");
    }
    while (posicao < texto.size() && isspace(static_cast<unsigned char>(texto[posicao]))) ++posicao;
    if (posicao != texto.size()) throw invalid_argument("Digite um numero inteiro valido.");
    return numero;
}
static void mostrarMenu() {
    cout << "\n========================================\n"
         << "=== INVENTARIO RPG ===\n"
         << "========================================\n"
         << "1 - Renomear personagem\n2 - Coletar item\n3 - Retirar item\n"
         << "4 - Listar itens\n5 - Listar categorias\n6 - Status\n0 - Sair\n";
}
static void mostrarItens(const Inventario& inventario) {
    vector<Item> itens = inventario.listar();
    if (itens.empty()) {
        cout << "Inventario vazio.\n";
        return;
    }
    cout << "Itens distintos: " << itens.size() << " | Maior peso total primeiro\n";
    for (const Item& item : itens) {
        cout << item.getNome() << " | " << item.getCategoria() << " | qtd: "
             << item.getQuantidade() << " | unitario: " << item.getPeso()
             << " g | total: " << item.getPesoTotal() << " g\n";
    }
}
static void mostrarCategorias(const Inventario& inventario) {
    set<string> categorias = inventario.categorias();
    if (categorias.empty()) cout << "Nenhuma categoria.\n";
    for (const string& categoria : categorias) cout << categoria << "\n";
}
static void mostrarStatus(const Personagem& personagem) {
    const Inventario& inv = personagem.getInventario();
    cout << "Personagem: " << personagem.getNome() << "\n"
         << "Peso: " << inv.pesoTotal() << " / " << inv.getCapacidade() << " g\n"
         << "Restante: " << inv.getCapacidade() - inv.pesoTotal() << " g\n";
    // Vinte partes representam a ocupacao da mochila, sem depender do terminal.
    int preenchidos = inv.pesoTotal() * 20 / inv.getCapacidade();
    cout << "Ocupacao: [";
    for (int i = 0; i < 20; ++i) cout << (i < preenchidos ? '#' : '-');
    cout << "] " << inv.pesoTotal() * 100 / inv.getCapacidade() << "%\n";
}
void executarMenu() {
    Personagem personagem;
    Repositorio repositorio("dados.txt");
    bool podeSalvar = true;
    try {
        repositorio.carregar(personagem);
    } catch (const exception& e) {
        cout << "Erro ao carregar: " << e.what() << ". Salvamento desativado para preservar o arquivo.\n";
        podeSalvar = false;
    }
    Inventario& inv = personagem.getInventario();
    while (cin) {
        if (!podeSalvar) cout << "ATENCAO: alteracoes desta sessao nao serao salvas.\n";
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
            default: throw invalid_argument("Opcao invalida.");
            }
        } catch (const exception& e) {
            if (!cin) break;
            cout << "Erro: " << e.what() << "\n";
        }
    }
    if (podeSalvar) {
        try {
            repositorio.salvar(personagem);
            cout << "Dados salvos.\n";
        } catch (const exception& e) {
            cout << "Erro ao salvar: " << e.what() << "\n";
        }
    }
    cout << "Ate logo!\n";
}
