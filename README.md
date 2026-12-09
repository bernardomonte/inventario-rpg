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

| Estrutura | Onde utilizo | Justificativa |
| --- | --- | --- |
| `map<string, Item>` | Classe Inventario | Permite identificar cada item pelo nome, facilitando buscas, remoções e o agrupamento de itens iguais, sem precisar percorrer toda a coleção. |
| `set<string>` | Método categorias() | Armazena as categorias sem duplicatas e mantém a ordem alfabética automaticamente. |
| `vector<Item>` | Método listar() | Permite criar uma lista dos itens para ordenação sem modificar o mapa original. |
| `std::sort` | Método listar() | Organiza os itens pelo peso total, do maior para o menor. |
| `operator<` | Classe Item | Define o critério utilizado na ordenação. Em caso de empate de peso, considera a ordem alfabética dos nomes. |

Essas estruturas permitem separar o armazenamento, a busca e a apresentação dos dados, evitando a necessidade de implementar estruturas de dados manualmente.

## Como usei a IA

- **Ferramenta e modelo:** ChatGPT — GPT-6.2.
- **Desenvolvimento:** implementação de um inventário de RPG modularizado em C++11, seguindo os requisitos de utilização da STL e separação entre lógica e interface.
- **Aprimoramentos:** inclusão de testes para limites de peso, entradas inválidas, empilhamento, desempates e valores numéricos extremos.
- **Validação:** compilação e execução dos cenários de teste no Windows, utilizando G++ 16.2.0. Todos os testes automatizados da Unidade 2 passaram sem avisos de compilação.
- **Decisões de implementação:** manutenção da interface em terminal e utilização exclusiva da biblioteca padrão do C++, evitando dependências externas e complexidade desnecessária.