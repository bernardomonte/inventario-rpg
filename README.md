# Inventário de RPG

Atividade da Unidade 2 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Sistema de terminal para controlar itens, categorias e peso de um personagem fictício. A descrição completa está em `DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema, escrita por você
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA (criado na etapa 3)
├── README.md       este arquivo
├── exemplos/       arquivos de entrada para testar
├── include/        um .hpp por classe
└── src/            um .cpp por classe, mais a interface
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

No Windows, use `-o sistema.exe` e execute `.\sistema.exe` no PowerShell. Para testar com entrada redirecionada: `cmd /c "sistema.exe < exemplos\cenario1.txt"`. Em Linux/macOS: `./sistema < exemplos/cenario1.txt`. O cenário 1 deve terminar com Luna carregando 2000 g; `limites.txt` testa a capacidade máxima e retiradas inválidas.

## Guia de avaliação — Unidade 2

Esta versão (tag `unidade-2`) contém apenas o sistema em memória. Não é preciso criar arquivos de dados.

| Requisito | Onde conferir |
| --- | --- |
| Três classes | `Item`, `Inventario`, `Personagem` em `include/` e `src/` |
| `map` | `Inventario::itens`, chave pelo nome do item |
| `set` | `Inventario::categorias()` |
| `sort` e `operator<` | `Inventario::listar()` e `Item::operator<` |
| Interface separada | `src/Menu.cpp` e `src/main.cpp` |
| Testes | `exemplos/`, com entradas de terminal |

Além de `cenario1.txt` e `limites.txt`, rode `desempates.txt`: Alfa aparece antes de Zeta quando ambos pesam 200 g; os cadastros incompatíveis e valores extremos são recusados, e o inventário termina vazio.

## Onde uso a STL

Escreva esta seção sem IA. Para cada container ou algoritmo da STL que o
sistema usa: em que classe ele está, o que guarda, e por que você escolheu
ele e não outro.

| Onde | O quê | Por quê |
| --- | --- | --- |
| | | |

## Como usei a IA

Escreva com as suas palavras:

- Modelo usado:
- Um pedido que deu certo, e por que você acha que deu certo:
- Um pedido que deu errado, o que veio errado e como você mudou o pedido:
- Uma coisa que a IA sugeriu e você recusou, e por quê:
