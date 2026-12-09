# Revisão da Unidade 2

Revisão feita em 08/12/2026 a partir da tag `unidade-2`, na branch `revisao-unidade-2`. A branch `main` e as tags `unidade-2` e `unidade-3` não foram alteradas. A tag `unidade-2-revisada` foi criada somente depois de todos os testes passarem.

O escopo continua sendo a Unidade 2: sistema em memória, sem persistência, sem arquivos de dados e sem o tratamento de exceções da Unidade 3. O contrato `bool` de `Inventario::coletar`, `Inventario::retirar` e `Personagem::renomear` foi preservado.

## Comandos

Compilar o sistema:

```bash
g++ -std=c++11 -Wall -Wextra -Werror src/*.cpp -Iinclude -o sistema
./sistema
```

Compilar e executar os testes diretos:

```bash
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/dominio.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp -o teste_dominio
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/interface.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp src/Menu.cpp -o teste_interface
./teste_dominio
./teste_interface
```

Automatizador no Windows:

```powershell
powershell -ExecutionPolicy Bypass -File testes\executar_testes.ps1
```

O script usa uma pasta temporária, compila com as mesmas opções, executa os dois testes e os três cenários de `exemplos/`, confere as saídas e remove a pasta ao final. Para escolher outro compilador: `-Compilador "C:\msys64\ucrt64\bin\g++.exe"`.

## Commits da revisão

| Commit | Etapa | Resumo |
| --- | --- | --- |
| `a57c19c` | 1. Robustez do domínio | `Item` com construtor privado, validação centralizada, `Texto.hpp` e contrato `bool`. |
| `9817cb6` | 2. Desempenho | `pesoAcumulado` em O(1), cópia, atribuição, movimentação e troca consistentes. |
| `1cbc922` | 3. Interface | Layout da Unidade 3 adaptado, CRLF, EOF e entradas inválidas sem exceções. |
| `f251d04` | 4. Testes | `testes/dominio.cpp`, `testes/interface.cpp` e `testes/executar_testes.ps1`. |
| commit desta documentação | 5. Documentação | Este arquivo e atualização do `README.md`. |

## Robustez do domínio

- O construtor de `Item` é privado. Apenas `Inventario` cria itens, e somente depois de chamar `Item::dadosValidos`.
- `Item::dadosValidos` recusa nome ou categoria vazios, apenas com espaços, ou com `;`, CR ou LF; recusa peso ou quantidade não positivos; e recusa produto acima de `INT_MAX`.
- `Item::setQuantidade` também é privado e valida a nova quantidade antes de alterar o objeto. Ele é usado no empilhamento e na retirada parcial.
- `Inventario::coletar` valida antes de alterar. A capacidade é conferida com `long long`, evitando overflow. Item incompatível, quantidade inválida ou excesso de peso não mudam itens nem `pesoAcumulado`.
- `Inventario::retirar` recusa quantidade não positiva, item inexistente ou quantidade maior que a disponível.
- `Personagem::renomear` usa `Texto::campoValido`. Nome vazio, só com espaços, com `;`, CR ou LF é recusado.
- `Item::getPesoTotal()` devolve `int`; a validação garante que o produto não passa de `INT_MAX`. Como a capacidade é 20000 g, os itens válidos ficam bem abaixo desse limite.

## Desempenho

- `pesoAcumulado` começa em zero e só é alterado depois de uma operação bem-sucedida.
- `pesoTotal()` devolve o acumulado em O(1).
- A cópia copia o mapa e o acumulado. A atribuição faz o mesmo com autoatribuição protegida.
- A movimentação move o mapa, copia o acumulado e deixa a origem com o mapa limpo e o acumulado zerado. A atribuição por movimentação faz o mesmo.
- `std::swap` usa movimentação e mantém os dois acumulados coerentes.
- Foram preservados `std::map`, `std::set`, `std::vector`, `std::sort` e `Item::operator<`.

Complexidade para `n` itens e `c` categorias:

| Operação | Tempo | Memória adicional |
| --- | --- | --- |
| `Inventario::pesoTotal` | O(1) | O(1) |
| `Inventario::coletar` | O(log n) | O(1) |
| `Inventario::retirar` | O(log n) | O(1) |
| `Inventario::listar` | O(n log n) | O(n) |
| `Inventario::categorias` | O(n log c) | O(c) |
| Cópia de `Inventario` | O(n) | O(n) |
| Movimentação de `Inventario` | O(1) com o alocador padrão | O(1) |

## Benchmark real

O mesmo programa foi compilado com `-O2 -Wall -Wextra -Werror` contra a tag `unidade-2` (antes) e contra a revisão (depois). Ele constrói 20.000 itens distintos de 1 g e chama `pesoTotal()` 20.000 vezes. A soma final foi 400.000.000 nas seis execuções, confirmando o mesmo trabalho. Três execuções de cada versão, em 08/12/2026, Windows 10.0.26300, MSYS2 UCRT64, g++ 16.2.0.

| Operação | Antes (`unidade-2`) | Depois (`revisao-unidade-2`) |
| --- | ---: | ---: |
| Construir 20.000 itens | 1,87638–1,91955 s | 0,0118057–0,0160067 s |
| 20.000 chamadas a `pesoTotal()` | 3,85946–3,95801 s | 0,0000178–0,0000369 s |
| Total aproximado | 5,73584–5,87756 s | 0,0118235–0,0160436 s |

Nesta medição, o total ficou aproximadamente 357 a 497 vezes menor. A construção ficou cerca de 117 a 163 vezes mais rápida, e as consultas de peso cerca de 105 mil a 222 mil vezes mais rápidas. Os valores variam entre execuções; os números acima são os medidos, não estimativas.

A melhoria vem de `pesoAcumulado`: antes, cada `coletar` recalculava o peso total para conferir a capacidade, e cada `pesoTotal()` percorria o mapa. Agora o total é mantido em O(1).

O benchmark foi um programa separado de auditoria. Ele não faz parte do automatizador nem foi incluído no repositório.

## Interface

- `Texto::removerCR` remove o CR que sobra de arquivos Windows após o `getline`.
- Em EOF, `lerTexto` devolve `false` sem imprimir erro. O menu encerra e imprime `Ate logo!`.
- Números são convertidos por um parser manual, sem `stoi` e sem `try/catch`. Ele distingue entrada inválida de número fora do intervalo de `int`.
- Texto no lugar de número, número com sobra (`250abc`), opção inexistente, nome vazio e nome com `;` são recusados com mensagem.
- A listagem usa colunas alinhadas e a barra de status mostra peso, restante, ocupação e porcentagem, no estilo da Unidade 3.
- Não há persistência, backup, `dados.txt` nem mensagem de salvamento.

## Testes

`testes/dominio.cpp` cobre:

- validação de texto e de números em `Item::dadosValidos`;
- inventário vazio, empilhamento e recusas sem alteração;
- ordenação por peso total e desempate por nome;
- categorias sem repetição e em ordem alfabética;
- retirada parcial, total e inválida;
- capacidade exata de 20000 g e excesso;
- produtos `INT_MAX * 2`, `INT_MAX * INT_MAX` e produto no limite de `int`;
- cópia, atribuição, movimentação e `std::swap`, incluindo origem movida vazia e zerada;
- `Personagem` com nome padrão, renomeação válida e inválida, cópia e movimentação;
- 20.000 itens de 1 g e recusa do item 20.001.

`testes/interface.cpp` cobre:

- menu, saída normal e ausência de mensagens de persistência;
- fluxo de renomear, coletar, empilhar, listar, categorias e status;
- item incompatível, limite de peso e capacidade cheia;
- texto no lugar de número, número fora do intervalo, opção inexistente, nome vazio e nome com separador;
- peso negativo, peso com sobra e retirada negativa;
- inventário vazio e categorias vazias;
- CRLF sem CR residual na saída;
- EOF imediato, EOF no meio da coleta e opção 0 sem quebra de linha final.

O script `testes/executar_testes.ps1` compila o sistema e os testes, executa os cenários de `exemplos/` em pastas separadas, compara trechos das saídas e tenta compilar com sanitizadores. Ele termina com código 0 apenas se tudo passar e remove a pasta temporária no `finally`.

## Resultados reais

Execução do automatizador em 08/12/2026:

```text
== Compilacao ==
OK: compilou sistema
OK: compilou teste_dominio
OK: compilou teste_interface
== Testes diretos ==
OK: testes do dominio da Unidade 2
OK: testes do dominio
OK: testes da interface da Unidade 2
OK: testes da interface
== Cenarios do menu ==
OK: cenario1
OK: limites
OK: desempates
== Sanitizadores ==
Sanitizadores indisponiveis neste compilador (falha de compilacao ou link).
RESULTADO: todos os testes passaram
```

Sanitizadores: o GCC 16.2.0 do MSYS2 UCRT64 não conseguiu linkar `-fsanitize=address,undefined` (`cannot find -lasan` e `-lubsan`). O script detecta isso e registra a indisponibilidade; não houve execução com sanitizadores neste ambiente.

## Auditoria do OpenCode com Big Pickle

A revisão foi feita em etapas, com um commit independente após os testes de cada etapa. Sugestões aceitas, rejeitadas e modificadas:

| Tema | Decisão | Justificativa |
| --- | --- | --- |
| Manter o contrato `bool` da Unidade 2 | Aceita | Evita introduzir as exceções da Unidade 3 e preserva a API original. |
| Validar os dados dentro de `Item` | Aceita e adaptada | Sem exceções, o construtor ficou privado e `Item::dadosValidos` devolve `bool`. |
| Criar `Texto.hpp` | Aceita | Concentra três funções pequenas de texto, sem hierarquia de classes nem dependência nova. |
| `pesoAcumulado` em O(1) | Aceita | Elimina o custo O(n) de `pesoTotal()` e o O(n²) da construção; o benchmark confirma. |
| Cópia, movimentação e troca explícitas | Aceita | Garantem que o acumulado acompanhe o mapa e que a origem movida fique vazia e zerada. |
| Reaproveitar o layout da Unidade 3 | Aceita com adaptação | A interface ficou mais legível, mas sem persistência e sem `try/catch`. |
| `std::stoi` com `try/catch` na interface | Rejeitada | Introduziria o tratamento de exceções da Unidade 3; foi usado um parser manual com código de erro. |
| Persistência, backup e arquivos de dados | Rejeitada | Fora do escopo da Unidade 2. |
| Construtor público de `Item` sem exceções | Rejeitada/modificada | Um construtor público não teria como recusar dados sem exceções; a criação ficou privada e centralizada no `Inventario`. |
| `unordered_map`, lambda ou `unique_ptr` | Rejeitada | O estudante ainda não viu esses recursos; a revisão preserva `map`, `set`, `vector`, `sort` e `operator<`. |
| Sanitizadores | Não disponíveis | O compilador não tem as bibliotecas `asan`/`ubsan`; o script tenta e informa, em vez de declarar sucesso inexistente. |
| Testes em pasta temporária | Aceita | Evita criar binários ou dados no projeto e impede contaminação entre cenários. |

## Limitações e pendências

- A Unidade 2 continua sem persistência, backup ou arquivos de dados. Isso é intencional.
- O contrato de erro é `bool`; a mensagem de `coletar` é genérica e não diz qual regra falhou. A mensagem específica exigiria outro contrato ou exceções, que ficaram para a Unidade 3.
- `Item::getPesoTotal()` devolve `int`. A validação garante o produto dentro de `int`, mas uma mudança futura na capacidade ou no tipo exigiria revisar essa garantia.
- O movimento de `Personagem` é implícito e usa o movimento de `Inventario`. O inventário da origem fica vazio e zerado; o nome da origem não é testado porque o estado de um `std::string` movido é válido, mas não especificado.
- Os testes da interface usam `istringstream`/`ostringstream`, não um terminal real. Codificação do console e cores não são testadas.
- Sanitizadores não estavam disponíveis neste ambiente. Não houve execução com ASan ou UBSan.
- O benchmark é um programa separado e depende da máquina; os números não são uma garantia para outros ambientes.
- O automatizador é PowerShell/Windows. Em Linux/macOS, os comandos manuais do README continuam válidos.
- A branch `revisao-unidade-2` não foi mesclada na `main`. As tags originais não foram alteradas.

## Afirmações desatualizadas que o estudante precisa corrigir

- A seção protegida "Como usei a IA" do `README.md` diz que não há registro de utilização do OpenCode. Esta revisão usou OpenCode com Big Pickle; o registro técnico está neste arquivo. A seção é pessoal e não foi editada.
- A seção "Como usei a IA" também cita apenas ChatGPT (GPT-6.2). O estudante deve decidir se quer mencionar a revisão com OpenCode.
- O `DESCRICAO.md` não menciona a recusa de `;`, CR e LF em nomes e categorias, nem a proteção interna contra produto acima de `INT_MAX`. Se quiser que a descrição cubra essas regras, o estudante deve atualizá-la.
- O `PLANO.md` descreve o plano original e não menciona esta revisão. Não foi alterado.
- A tag `unidade-2` mantém o README e o código originais. As atualizações de comandos, guia e testes estão na branch `revisao-unidade-2` e na tag `unidade-2-revisada`.
- As seções "Onde uso a STL" e "Como usei a IA" do `README.md` não foram editadas. "Onde uso a STL" continua correto; "Como usei a IA" precisa da revisão do estudante.
