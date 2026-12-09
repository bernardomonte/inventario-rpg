# Inventário de RPG

Atividade da Unidade 2 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Sistema de terminal para controlar itens, categorias e peso de um personagem fictício. A descrição completa está em `DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    descrição e regras do sistema
├── ENUNCIADO.md    a atividade
├── PLANO.md        planejamento das classes e etapas
├── README.md       este arquivo
├── docs/           revisão técnica e resultados da revisão
├── exemplos/       arquivos de entrada para testar
├── include/        um .hpp por classe
├── src/            um .cpp por classe, mais a interface
└── testes/         testes de domínio, interface e automatizador
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra -Werror src/*.cpp -Iinclude -o sistema
./sistema
```

No Windows, use `-o sistema.exe` e execute `.\sistema.exe` no PowerShell. Para testar com entrada redirecionada: `cmd /c "sistema.exe < exemplos\cenario1.txt"`. Em Linux/macOS: `./sistema < exemplos/cenario1.txt`. O cenário 1 deve terminar com Luna carregando 2000 g; `limites.txt` testa a capacidade máxima e retiradas inválidas.

## Testes

Compile e execute os testes diretos:

```bash
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/dominio.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp -o teste_dominio
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/interface.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp src/Menu.cpp -o teste_interface
./teste_dominio
./teste_interface
```

No Windows, o automatizador faz tudo em uma pasta temporária:

```powershell
powershell -ExecutionPolicy Bypass -File testes\executar_testes.ps1
```

Ele compila o sistema e os dois testes, executa `cenario1.txt`, `limites.txt` e `desempates.txt`, confere as saídas e remove a pasta ao final. Para usar outro compilador: `-Compilador "C:\msys64\ucrt64\bin\g++.exe"`.

## Guia de avaliação — Unidade 2

A tag `unidade-2` preserva a entrega original. Esta revisão está na branch `revisao-unidade-2` e na tag `unidade-2-revisada`. As duas versões contêm apenas o sistema em memória; não há arquivos de dados, persistência nem backup.

| Requisito | Onde conferir |
| --- | --- |
| Três classes | `Item`, `Inventario`, `Personagem` em `include/` e `src/` |
| `map` | `Inventario::itens`, chave pelo nome do item |
| `set` | `Inventario::categorias()` |
| `sort` e `operator<` | `Inventario::listar()` e `Item::operator<` |
| Interface separada | `src/Menu.cpp` e `src/main.cpp` |
| Robustez do domínio | `Item::dadosValidos`, `Texto.hpp` e o contrato `bool` de `coletar`, `retirar` e `renomear` |
| Desempenho | `Inventario::pesoAcumulado` e `pesoTotal()` em O(1) |
| Entrada e saída | CRLF, EOF, números inválidos e alinhamento em `src/Menu.cpp` |
| Testes | `testes/dominio.cpp`, `testes/interface.cpp`, `testes/executar_testes.ps1` |
| Documentação | `docs/REVISAO_UNIDADE_2.md` |

Além de `cenario1.txt` e `limites.txt`, rode `desempates.txt`: Alfa aparece antes de Zeta quando ambos pesam 200 g; os cadastros incompatíveis e valores extremos são recusados, e o inventário termina vazio.

## Revisão da Unidade 2

A revisão manteve o contrato `bool` da Unidade 2 e não introduziu persistência nem exceções. As mudanças principais foram: validação centralizada em `Item` e `Texto`, `pesoAcumulado` em O(1) com cópia e movimentação consistentes, e uma interface com CRLF, EOF e entradas inválidas tratados. O benchmark e os resultados reais estão em [`docs/REVISAO_UNIDADE_2.md`](docs/REVISAO_UNIDADE_2.md).

## Onde uso a STL

| Estrutura | Local | Finalidade e justificativa |
| --- | --- | --- |
| `map<string, Item>` | `Inventario::itens` | A chave é o nome do item. Permite buscar, retirar e empilhar itens sem procurar manualmente em toda a coleção. |
| `set<string>` | `Inventario::categorias()` | Reúne as categorias presentes sem repetição e em ordem alfabética. |
| `vector<Item>` | `Inventario::listar()` | Cria uma cópia dos itens para ordenação sem alterar o mapa original. |
| `std::sort` e `Item::operator<` | `Inventario::listar()` e classe `Item` | Ordenam pelo peso total decrescente; em caso de empate, pelo nome crescente. |

O mapa serve para armazenamento e busca; o vetor serve para exibir os itens em uma ordem diferente da ordem das chaves. O conjunto evita a necessidade de verificar categorias repetidas manualmente.

## Como usei a IA

Registro técnico do desenvolvimento, organizado com apoio do ChatGPT (GPT-6.2).

- **Pedido que deu certo:** desenvolver um inventário em C++11 conforme as aulas e os dois enunciados, com classes separadas, STL e testes. O pedido tinha restrições claras sobre a linguagem, as bibliotecas e o comportamento esperado. A compilação e os três cenários da Unidade 2 passaram no Windows, com G++ 16.2.0.
- **Pedido que precisou de ajuste:** o primeiro pacote de entrega ainda mantinha instruções de preenchimento no README. Depois de identificar essa pendência, o pedido foi refinado para concluir a documentação e conferir a correspondência entre texto, código e testes.
- **Sugestão não adotada:** a primeira estratégia de entrega previa várias etapas manuais de preenchimento e publicação. Foi solicitada uma orientação mais direta e automatizada, com as versões separadas por tags, sem abandonar os testes nem alterar artificialmente as datas dos commits.
- **Ferramenta utilizada:** ChatGPT. Não há registro de utilização do OpenCode neste desenvolvimento.
