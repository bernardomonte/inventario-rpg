#include "Menu.hpp"
#include "Personagem.hpp"
#include "Repositorio.hpp"
#include <iostream>
#include <sstream>

using namespace std;

static bool lerTexto(const string& pergunta, string& texto) {
    cout << pergunta << "\n";
    return static_cast<bool>(getline(cin, texto));
}
static bool lerNumero(const string& pergunta, int& numero) {
    string texto;
    if (!lerTexto(pergunta, texto)) return false;
    istringstream entrada(texto);
    char sobra;
    if (!(entrada >> numero) || (entrada >> sobra)) {
        cout << "Erro: digite um numero inteiro valido.\n";
        return false;
    }
    return true;
}
static void mostrarMenu() {
    cout << "\n=== INVENTARIO RPG ===\n"
         << "1 - Renomear personagem\n2 - Coletar item\n3 - Retirar item\n"
         << "4 - Listar itens\n5 - Listar categorias\n6 - Status\n0 - Sair\n";
}
static void mostrarItens(const Inventario& inventario) {
    vector<Item> itens = inventario.listar();
    if (itens.empty()) cout << "Inventario vazio.\n";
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
}
void executarMenu() {
    Personagem personagem;
    Repositorio repositorio("dados.txt");
    bool podeSalvar = repositorio.carregar(personagem);
    if (!podeSalvar) cout << "Erro: arquivo de dados invalido ou inacessivel. Salvamento desativado.\n";
    Inventario& inv = personagem.getInventario();
    while (cin) {
        mostrarMenu();
        int opcao;
        if (!lerNumero("Opcao:", opcao)) continue;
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
            if (!lerTexto("Nome do item:", nome) || !lerTexto("Categoria:", categoria) ||
                !lerNumero("Peso unitario (g):", peso) || !lerNumero("Quantidade:", quantidade)) break;
            if (inv.coletar(nome, categoria, peso, quantidade)) cout << "Item coletado.\n";
            else cout << "Erro: dados invalidos, item incompativel ou limite de peso.\n";
            break;
        case 3:
            if (!lerTexto("Nome do item:", nome) || !lerNumero("Quantidade:", quantidade)) break;
            if (inv.retirar(nome, quantidade)) cout << "Item retirado.\n";
            else cout << "Erro: item inexistente ou quantidade invalida.\n";
            break;
        case 4: mostrarItens(inv); break;
        case 5: mostrarCategorias(inv); break;
        case 6: mostrarStatus(personagem); break;
        default: cout << "Erro: opcao invalida.\n";
        }
    }
    if (podeSalvar && !repositorio.salvar(personagem)) cout << "Erro ao salvar dados.\n";
    cout << "Ate logo!\n";
}
