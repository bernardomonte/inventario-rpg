#include "Personagem.hpp"
#include <cassert>
#include <climits>
#include <stdexcept>
#include <iostream>
#include <string>
#include <utility>

static bool rejeitaItem(int peso, int quantidade) {
    try { Item item("Teste", "Teste", peso, quantidade); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

static bool rejeitaQuantidade(Item& item, int quantidade) {
    try { item.setQuantidade(quantidade); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}

static std::string mensagemDeItem(int peso, int quantidade) {
    try { Item item("Teste", "Teste", peso, quantidade); }
    catch (const std::invalid_argument& e) { return e.what(); }
    return "";
}

static std::string mensagemDeColeta(Inventario& inventario, const std::string& nome,
                                    const std::string& categoria, int peso, int quantidade) {
    try { inventario.coletar(nome, categoria, peso, quantidade); }
    catch (const std::invalid_argument& e) { return e.what(); }
    return "";
}

static std::string mensagemDeRetirada(Inventario& inventario, const std::string& nome, int quantidade) {
    try { inventario.retirar(nome, quantidade); }
    catch (const std::invalid_argument& e) { return e.what(); }
    return "";
}

static std::string mensagemDeRenomear(Personagem& personagem, const std::string& nome) {
    try { personagem.renomear(nome); }
    catch (const std::invalid_argument& e) { return e.what(); }
    return "";
}

int main() {
    Personagem p;
    Inventario& inv = p.getInventario();
    assert(p.getNome() == "Aventureiro");
    assert(inv.listar().empty());
    assert(inv.getCapacidade() == 20000);

    assert(rejeitaItem(0, 1));
    assert(rejeitaItem(1, 0));
    assert(rejeitaItem(-1, 1));
    assert(rejeitaItem(1, -1));
    assert(rejeitaItem(INT_MAX, 2));
    assert(rejeitaItem(INT_MAX, INT_MAX));
    assert(mensagemDeItem(0, 1) == "Peso deve ser maior que zero");
    assert(mensagemDeItem(-1, 1) == "Peso deve ser maior que zero");
    assert(mensagemDeItem(1, 0) == "Quantidade deve ser maior que zero");
    assert(mensagemDeItem(1, -1) == "Quantidade deve ser maior que zero");
    assert(mensagemDeItem(INT_MAX, 2) == "Peso total do item excede o limite de um inteiro");

    Item limitePeso("PesoMaximo", "Teste", INT_MAX, 1);
    assert(limitePeso.getPesoTotal() == INT_MAX);
    Item limiteQuantidade("QuantidadeMaxima", "Teste", 1, INT_MAX);
    assert(limiteQuantidade.getPesoTotal() == INT_MAX);
    Item ajustavel("Ajustavel", "Teste", 1, 1);
    ajustavel.setQuantidade(INT_MAX);
    assert(ajustavel.getQuantidade() == INT_MAX && ajustavel.getPesoTotal() == INT_MAX);

    Item mutavel("Mutavel", "Teste", 10, 2);
    assert(mutavel.getPesoTotal() == 20);
    assert(rejeitaQuantidade(mutavel, 0));
    assert(mutavel.getQuantidade() == 2 && mutavel.getPesoTotal() == 20);
    assert(rejeitaQuantidade(mutavel, -1));
    assert(mutavel.getQuantidade() == 2 && mutavel.getPesoTotal() == 20);
    assert(rejeitaQuantidade(mutavel, INT_MAX));
    assert(mutavel.getQuantidade() == 2 && mutavel.getPesoTotal() == 20);
    mutavel.setQuantidade(3);
    assert(mutavel.getQuantidade() == 3 && mutavel.getPesoTotal() == 30);
    assert(rejeitaQuantidade(limitePeso, 2));
    assert(limitePeso.getQuantidade() == 1 && limitePeso.getPesoTotal() == INT_MAX);

    Item pesado("A", "Teste", 100, 2);
    Item leve("B", "Teste", 100, 1);
    assert(pesado < leve);
    assert(!(leve < pesado));
    Item empateAlfa("Alfa", "Teste", 100, 2);
    Item empateZeta("Zeta", "Teste", 200, 1);
    assert(empateAlfa < empateZeta);
    assert(!(empateZeta < empateAlfa));
    assert(!(empateAlfa < empateAlfa));

    inv.coletar("Zeta", "Material", 100, 2);
    inv.coletar("Alfa", "Material", 200, 1);
    assert(inv.listar()[0].getNome() == "Alfa");
    assert(inv.categorias().size() == 1);
    assert(inv.pesoTotal() == 400);
    bool erro = false;
    try { inv.coletar("Alfa", "Outro", 200, 1); }
    catch (const std::invalid_argument&) { erro = true; }
    assert(erro && inv.pesoTotal() == 400);
    erro = false;
    try { inv.retirar("Alfa", 2); }
    catch (const std::invalid_argument&) { erro = true; }
    assert(erro && inv.pesoTotal() == 400);
    inv.retirar("Zeta", 2);
    inv.retirar("Alfa", 1);
    assert(inv.listar().empty() && inv.categorias().empty());

    // Textos vazios ou formados apenas por espacos em branco, incluindo \v e \f.
    Inventario regras;
    const char* textosVazios[] = {"", " ", "\t\r", "\v\f"};
    for (int i = 0; i < 4; ++i) {
        assert(mensagemDeColeta(regras, textosVazios[i], "Material", 10, 1) ==
               "Nome nao pode ser vazio ou conter apenas espacos");
        assert(mensagemDeColeta(regras, "Pedra", textosVazios[i], 10, 1) ==
               "Categoria nao pode ser vazia ou conter apenas espacos");
        assert(regras.listar().empty() && regras.pesoTotal() == 0);
    }

    // Caracteres que quebrariam a serializacao em arquivo.
    assert(mensagemDeColeta(regras, "Po;cao", "Material", 10, 1) ==
           "Nome nao pode conter ponto e virgula ou quebra de linha");
    assert(mensagemDeColeta(regras, "Po\ncao", "Material", 10, 1) ==
           "Nome nao pode conter ponto e virgula ou quebra de linha");
    assert(mensagemDeColeta(regras, "Po\rcao", "Material", 10, 1) ==
           "Nome nao pode conter ponto e virgula ou quebra de linha");
    assert(mensagemDeColeta(regras, "Pedra", "Con;sumivel", 10, 1) ==
           "Categoria nao pode conter ponto e virgula ou quebra de linha");
    assert(mensagemDeColeta(regras, "Pedra", "Con\nsumivel", 10, 1) ==
           "Categoria nao pode conter ponto e virgula ou quebra de linha");
    assert(mensagemDeColeta(regras, "Pedra", "Con\rsumivel", 10, 1) ==
           "Categoria nao pode conter ponto e virgula ou quebra de linha");
    assert(regras.listar().empty() && regras.pesoTotal() == 0);

    // Peso e quantidade sao validados separadamente.
    assert(mensagemDeColeta(regras, "Pedra", "Material", 0, 1) ==
           "Peso deve ser maior que zero");
    assert(mensagemDeColeta(regras, "Pedra", "Material", -1, 1) ==
           "Peso deve ser maior que zero");
    assert(mensagemDeColeta(regras, "Pedra", "Material", 1, 0) ==
           "Quantidade deve ser maior que zero");
    assert(mensagemDeColeta(regras, "Pedra", "Material", 1, -1) ==
           "Quantidade deve ser maior que zero");
    assert(regras.listar().empty() && regras.pesoTotal() == 0);

    regras.coletar("Pedra Grande", "Material", 10, 1);
    assert(regras.listar().size() == 1 && regras.pesoTotal() == 10);

    // Incompatibilidade de nome tem prioridade sobre o limite de peso.
    Inventario conflito;
    conflito.coletar("Pocao", "Consumivel", 250, 1);
    assert(mensagemDeColeta(conflito, "Pocao", "Outro", 20000, 1) ==
           "Item de mesmo nome com categoria ou peso diferente");
    assert(mensagemDeColeta(conflito, "Pocao", "Consumivel", 20000, 1) ==
           "Item de mesmo nome com categoria ou peso diferente");
    assert(conflito.listar().size() == 1 && conflito.listar()[0].getQuantidade() == 1);
    assert(conflito.pesoTotal() == 250);

    // Limite exato, excesso e operacoes recusadas sem alteracao.
    Inventario limite;
    limite.coletar("Quase", "Material", 19999, 1);
    limite.coletar("Um", "Material", 1, 1);
    assert(limite.pesoTotal() == 20000);
    assert(mensagemDeColeta(limite, "Extra", "Material", 1, 1) ==
           "Limite de peso excedido");
    assert(limite.listar().size() == 2 && limite.pesoTotal() == 20000);

    // Produtos grandes sao recusados sem estourar int nem alterar o acumulado.
    Inventario numeros;
    assert(mensagemDeColeta(numeros, "Gigante", "Material", INT_MAX, 2) ==
           "Limite de peso excedido");
    assert(mensagemDeColeta(numeros, "Gigante", "Material", INT_MAX, INT_MAX) ==
           "Limite de peso excedido");
    assert(numeros.listar().empty() && numeros.pesoTotal() == 0);
    numeros.coletar("Carga", "Material", 10000, 2);
    assert(numeros.pesoTotal() == 20000);
    assert(mensagemDeColeta(numeros, "Carga", "Material", 10000, 1) ==
           "Limite de peso excedido");
    assert(numeros.pesoTotal() == 20000);
    assert(mensagemDeRetirada(numeros, "Carga", INT_MAX) ==
           "Quantidade maior que a disponivel no inventario");
    assert(numeros.pesoTotal() == 20000);
    numeros.retirar("Carga", 2);
    assert(numeros.pesoTotal() == 0);

    // Empilhamento valido e retiradas recusadas.
    Inventario pilha;
    pilha.coletar("Pocao", "Consumivel", 250, 1);
    pilha.coletar("Pocao", "Consumivel", 250, 2);
    assert(pilha.listar().size() == 1);
    assert(pilha.listar()[0].getQuantidade() == 3);
    assert(pilha.pesoTotal() == 750);
    assert(mensagemDeRetirada(pilha, "Inexistente", 1) == "Item inexistente");
    assert(mensagemDeRetirada(pilha, "Pocao", 0) == "Quantidade deve ser maior que zero");
    assert(mensagemDeRetirada(pilha, "Pocao", -1) == "Quantidade deve ser maior que zero");
    assert(mensagemDeRetirada(pilha, "Pocao", 4) ==
           "Quantidade maior que a disponivel no inventario");
    assert(pilha.listar().size() == 1 && pilha.listar()[0].getQuantidade() == 3);
    assert(pilha.pesoTotal() == 750);
    pilha.retirar("Pocao", 3);
    assert(pilha.listar().empty() && pilha.pesoTotal() == 0);

    // Peso acumulado acompanha copia, atribuicao e operacoes recusadas.
    Inventario base;
    base.coletar("Pedra", "Material", 100, 3);
    base.coletar("Pocao", "Consumivel", 250, 2);
    assert(base.pesoTotal() == 800);

    Inventario copia(base);
    assert(copia.pesoTotal() == 800);
    copia.retirar("Pedra", 1);
    assert(copia.pesoTotal() == 700);
    assert(base.pesoTotal() == 800);

    Inventario atribuido;
    atribuido = base;
    assert(atribuido.pesoTotal() == 800);
    atribuido.coletar("Pedra", "Material", 100, 1);
    assert(atribuido.pesoTotal() == 900);
    assert(base.pesoTotal() == 800);

    // Movimentacao: o acumulado acompanha e a origem fica vazia e zerada.
    Inventario origemMovel;
    origemMovel.coletar("Machado", "Arma", 700, 2);
    origemMovel.coletar("Corda", "Utilidade", 50, 4);
    assert(origemMovel.pesoTotal() == 1600);

    Inventario movido(std::move(origemMovel));
    assert(movido.pesoTotal() == 1600);
    assert(movido.listar().size() == 2);
    assert(origemMovel.pesoTotal() == 0);
    assert(origemMovel.listar().empty());

    Inventario destinoMovel;
    destinoMovel.coletar("Antigo", "Material", 10, 1);
    destinoMovel = std::move(movido);
    assert(destinoMovel.pesoTotal() == 1600);
    assert(destinoMovel.listar().size() == 2);
    assert(movido.pesoTotal() == 0);
    assert(movido.listar().empty());

    // A troca tambem usa movimentacao e preserva os dois acumulados.
    Inventario outroLado;
    outroLado.coletar("Leve", "Material", 100, 1);
    std::swap(destinoMovel, outroLado);
    assert(destinoMovel.pesoTotal() == 100);
    assert(outroLado.pesoTotal() == 1600);

    // O personagem movido continua com nome e peso coerentes.
    Personagem pessoaMovel;
    pessoaMovel.renomear("Luna");
    pessoaMovel.getInventario().coletar("Pocao", "Consumivel", 250, 2);
    Personagem pessoaRecebida(std::move(pessoaMovel));
    assert(pessoaRecebida.getNome() == "Luna");
    assert(pessoaRecebida.getInventario().pesoTotal() == 500);
    assert(pessoaMovel.getInventario().pesoTotal() == 0);

    assert(mensagemDeColeta(base, "Pedra", "Outro", 100, 1) ==
           "Item de mesmo nome com categoria ou peso diferente");
    assert(base.pesoTotal() == 800);
    assert(mensagemDeRetirada(base, "Pedra", 4) ==
           "Quantidade maior que a disponivel no inventario");
    assert(base.pesoTotal() == 800);

    // 20000 itens distintos preenchem exatamente a capacidade.
    Inventario cheio;
    for (int i = 0; i < 20000; ++i) {
        const std::string nome = "Item" + std::to_string(i);
        cheio.coletar(nome, "Material", 1, 1);
    }
    assert(cheio.pesoTotal() == 20000);
    assert(cheio.listar().size() == 20000);
    assert(mensagemDeColeta(cheio, "Extra", "Material", 1, 1) ==
           "Limite de peso excedido");
    assert(cheio.pesoTotal() == 20000);
    cheio.retirar("Item0", 1);
    assert(cheio.pesoTotal() == 19999);
    assert(cheio.listar().size() == 19999);

    // Nome do personagem segue as mesmas regras e so muda quando aceito.
    Personagem nomeavel;
    assert(mensagemDeRenomear(nomeavel, "") ==
           "Nome nao pode ser vazio ou conter apenas espacos");
    assert(mensagemDeRenomear(nomeavel, " \t\r") ==
           "Nome nao pode ser vazio ou conter apenas espacos");
    assert(mensagemDeRenomear(nomeavel, "\v\f") ==
           "Nome nao pode ser vazio ou conter apenas espacos");
    assert(mensagemDeRenomear(nomeavel, "Lu;na") ==
           "Nome nao pode conter ponto e virgula ou quebra de linha");
    assert(mensagemDeRenomear(nomeavel, "Lu\nna") ==
           "Nome nao pode conter ponto e virgula ou quebra de linha");
    assert(mensagemDeRenomear(nomeavel, "Lu\rna") ==
           "Nome nao pode conter ponto e virgula ou quebra de linha");
    assert(nomeavel.getNome() == "Aventureiro");
    nomeavel.renomear("Luna");
    assert(nomeavel.getNome() == "Luna");
    assert(mensagemDeRenomear(nomeavel, "") ==
           "Nome nao pode ser vazio ou conter apenas espacos");
    assert(nomeavel.getNome() == "Luna");

    std::cout << "OK: testes diretos do dominio\n";
}
