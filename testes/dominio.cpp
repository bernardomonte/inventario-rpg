#include "Inventario.hpp"
#include "Personagem.hpp"
#include <climits>
#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace {
void exigir(bool condicao, const char* mensagem) {
    if (!condicao) {
        std::cerr << "FALHA: " << mensagem << "\n";
        std::exit(EXIT_FAILURE);
    }
}
}

int main() {
    // Validacao de texto e de numeros no proprio Item.
    exigir(Item::dadosValidos("Pocao", "Consumivel", 250, 2), "item valido");
    exigir(!Item::dadosValidos("", "Consumivel", 250, 2), "nome vazio");
    exigir(!Item::dadosValidos("   ", "Consumivel", 250, 2), "nome so com espacos");
    exigir(!Item::dadosValidos("Po;cao", "Consumivel", 250, 2), "nome com separador");
    exigir(!Item::dadosValidos("Pocao", "Cons\r\numivel", 250, 2), "categoria com quebra de linha");
    exigir(!Item::dadosValidos("Pocao", "Consumivel", 0, 1), "peso zero");
    exigir(!Item::dadosValidos("Pocao", "Consumivel", -1, 1), "peso negativo");
    exigir(!Item::dadosValidos("Pocao", "Consumivel", 1, 0), "quantidade zero");
    exigir(!Item::dadosValidos("Pocao", "Consumivel", 1, -1), "quantidade negativa");
    exigir(!Item::dadosValidos("Gigante", "Material", INT_MAX, 2), "produto acima de int");
    exigir(!Item::dadosValidos("Gigante", "Material", INT_MAX, INT_MAX), "produto muito acima de int");
    exigir(Item::dadosValidos("Grande", "Material", 46340, 46340), "produto no limite de int");
    exigir(!Item::dadosValidos("Grande", "Material", 46341, 46341), "produto logo acima de int");

    // Inventario vazio e empilhamento.
    Inventario inv;
    exigir(inv.getCapacidade() == 20000, "capacidade de 20000");
    exigir(inv.pesoTotal() == 0, "peso inicial zero");
    exigir(inv.listar().empty(), "lista inicial vazia");
    exigir(inv.categorias().empty(), "categorias iniciais vazias");

    exigir(inv.coletar("Pocao", "Consumivel", 250, 2), "coletar pocao");
    exigir(inv.pesoTotal() == 500, "peso 500");
    exigir(inv.coletar("Pocao", "Consumivel", 250, 1), "empilhar pocao");
    exigir(inv.pesoTotal() == 750, "peso 750 apos empilhar");
    exigir(inv.listar().size() == 1, "empilhamento mantem um item");
    exigir(inv.listar()[0].getQuantidade() == 3, "quantidade empilhada");
    exigir(!inv.coletar("Pocao", "Outro", 250, 1), "categoria incompativel");
    exigir(!inv.coletar("Pocao", "Consumivel", 251, 1), "peso incompativel");
    exigir(inv.pesoTotal() == 750 && inv.listar().size() == 1, "recusas nao alteram o inventario");

    // Ordenacao: maior peso total, depois nome crescente.
    Inventario ordem;
    exigir(ordem.coletar("Zeta", "Material", 100, 2), "coletar Zeta");
    exigir(ordem.coletar("Alfa", "Material", 200, 1), "coletar Alfa");
    exigir(ordem.coletar("Beta", "Arma", 300, 1), "coletar Beta");
    const std::vector<Item> lista = ordem.listar();
    exigir(lista.size() == 3, "tres itens na listagem");
    exigir(lista[0].getNome() == "Beta", "maior peso primeiro");
    exigir(lista[1].getNome() == "Alfa", "empate resolvido por nome: Alfa");
    exigir(lista[2].getNome() == "Zeta", "empate resolvido por nome: Zeta");
    const std::set<std::string> categorias = ordem.categorias();
    exigir(categorias.size() == 2, "duas categorias");
    exigir(*categorias.begin() == "Arma", "categoria em ordem alfabetica");
    exigir(*categorias.rbegin() == "Material", "segunda categoria em ordem alfabetica");

    // Retirada parcial, total e recusas.
    Inventario rem;
    exigir(rem.coletar("Pocao", "Consumivel", 250, 3), "coletar tres pocoes");
    exigir(rem.retirar("Pocao", 1), "retirar uma pocao");
    exigir(rem.pesoTotal() == 500, "peso 500 apos retirada parcial");
    exigir(rem.retirar("Pocao", 2), "retirar o restante");
    exigir(rem.pesoTotal() == 0 && rem.listar().empty(), "inventario vazio apos retirar tudo");
    exigir(!rem.retirar("Pocao", 1), "retirar item inexistente");
    exigir(!rem.retirar("Pocao", 0), "retirar zero");
    exigir(!rem.retirar("Pocao", -1), "retirar quantidade negativa");

    // Capacidade exata e excesso.
    Inventario capacidade;
    exigir(capacidade.coletar("Quase", "Material", 19999, 1), "quase cheio");
    exigir(capacidade.coletar("Um", "Material", 1, 1), "completar capacidade");
    exigir(capacidade.pesoTotal() == 20000, "capacidade exata");
    exigir(!capacidade.coletar("Extra", "Material", 1, 1), "exceder capacidade");
    exigir(capacidade.pesoTotal() == 20000, "peso preservado apos excesso");
    exigir(capacidade.retirar("Quase", 1), "retirar item da capacidade");
    exigir(capacidade.pesoTotal() == 1, "peso restante apos retirada");

    // Produtos grandes sao recusados sem estourar int nem alterar o acumulado.
    Inventario numeros;
    exigir(!numeros.coletar("Gigante", "Material", INT_MAX, 2), "recusar INT_MAX * 2");
    exigir(!numeros.coletar("Gigante", "Material", INT_MAX, INT_MAX), "recusar INT_MAX * INT_MAX");
    exigir(!numeros.coletar("Gigante", "Material", INT_MAX, 1), "recusar peso acima da capacidade");
    exigir(numeros.pesoTotal() == 0 && numeros.listar().empty(), "sem estado apos numeros grandes");
    exigir(numeros.coletar("Carga", "Material", 10000, 2), "carga exata");
    exigir(numeros.pesoTotal() == 20000, "carga 20000");
    exigir(!numeros.coletar("Carga", "Material", 10000, 1), "carga extra recusada");

    // Copia, atribuicao, movimentacao e troca mantem o acumulado coerente.
    Inventario base;
    exigir(base.coletar("Machado", "Arma", 700, 2), "coletar machado");
    exigir(base.coletar("Corda", "Utilidade", 50, 4), "coletar corda");
    exigir(base.pesoTotal() == 1600, "base com 1600 g");

    Inventario copia(base);
    exigir(copia.pesoTotal() == 1600 && copia.listar().size() == 2, "copia completa");
    exigir(base.pesoTotal() == 1600, "origem da copia intacta");

    Inventario atribuido;
    exigir(atribuido.coletar("Pedra", "Material", 100, 1), "coletar pedra");
    atribuido = base;
    exigir(atribuido.pesoTotal() == 1600 && atribuido.listar().size() == 2, "atribuicao completa");
    exigir(base.pesoTotal() == 1600, "origem da atribuicao intacta");

    Inventario movido(std::move(copia));
    exigir(movido.pesoTotal() == 1600 && movido.listar().size() == 2, "movimentacao completa");
    exigir(copia.pesoTotal() == 0 && copia.listar().empty(), "origem movida vazia e zerada");

    Inventario destino;
    exigir(destino.coletar("Antigo", "Material", 10, 1), "coletar item antigo");
    destino = std::move(movido);
    exigir(destino.pesoTotal() == 1600 && destino.listar().size() == 2, "atribuicao por movimentacao");
    exigir(movido.pesoTotal() == 0 && movido.listar().empty(), "origem da movimentacao zerada");

    Inventario outroLado;
    exigir(outroLado.coletar("Leve", "Material", 100, 1), "coletar item leve");
    std::swap(destino, outroLado);
    exigir(destino.pesoTotal() == 100, "troca: destino com 100 g");
    exigir(outroLado.pesoTotal() == 1600, "troca: outro lado com 1600 g");

    // Personagem e seu inventario.
    Personagem personagem;
    exigir(personagem.getNome() == "Aventureiro", "nome padrao");
    exigir(personagem.renomear("Luna"), "renomear para Luna");
    exigir(personagem.getNome() == "Luna", "nome Luna");
    exigir(!personagem.renomear(""), "nome vazio recusado");
    exigir(!personagem.renomear("   "), "nome so com espacos recusado");
    exigir(!personagem.renomear("Lu;na"), "nome com separador recusado");
    exigir(!personagem.renomear("Lu\rna"), "nome com CR recusado");
    exigir(!personagem.renomear("Lu\nna"), "nome com LF recusado");
    exigir(personagem.getNome() == "Luna", "nome preservado apos recusas");
    exigir(personagem.getInventario().coletar("Pocao", "Consumivel", 250, 2), "personagem coleta");
    exigir(personagem.getInventario().pesoTotal() == 500, "personagem com 500 g");

    Personagem copiaPersonagem(personagem);
    exigir(copiaPersonagem.getNome() == "Luna", "copia do personagem");
    exigir(copiaPersonagem.getInventario().pesoTotal() == 500, "copia do inventario do personagem");

    Personagem recebida(std::move(personagem));
    exigir(recebida.getNome() == "Luna", "personagem movido");
    exigir(recebida.getInventario().pesoTotal() == 500, "inventario do personagem movido");
    exigir(personagem.getInventario().pesoTotal() == 0, "origem do personagem zerada");
    exigir(personagem.getInventario().listar().empty(), "origem do personagem vazia");

    // Muitos itens: confirma o acumulado e a capacidade.
    Inventario muitos;
    for (int i = 0; i < 20000; ++i) {
        exigir(muitos.coletar("Item" + std::to_string(i), "Material", 1, 1),
               "coletar um dos 20000 itens");
    }
    exigir(muitos.pesoTotal() == 20000, "20000 itens com 20000 g");
    exigir(!muitos.coletar("Extra", "Material", 1, 1), "20001o item recusado");

    std::cout << "OK: testes do dominio da Unidade 2\n";
    return 0;
}
