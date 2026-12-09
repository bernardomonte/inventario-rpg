# Documentação técnica

Atualizado em 08/12/2026. Medições feitas em Windows 10.0.26300, MSYS2 UCRT64, g++ 16.2.0.

Este documento complementa o `README.md` com arquitetura, regras de persistência, contrato das exceções, complexidade, resultados reais e o registro da auditoria. A descrição do sistema continua em `DESCRICAO.md`, que é mantido pelo estudante.

## Comandos

Compilar o sistema:

```bash
g++ -std=c++11 -Wall -Wextra -Werror src/*.cpp -Iinclude -o sistema
```

Testes manuais (execute em uma pasta isolada, sem `dados.txt` real):

```bash
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/dominio.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp -o teste_dominio
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/interface.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp src/Repositorio.cpp src/Menu.cpp -o teste_interface
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/persistencia.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp src/Repositorio.cpp -o teste_persistencia
```

Automatizador no Windows:

```powershell
powershell -ExecutionPolicy Bypass -File testes\executar_testes.ps1
```

O script usa uma pasta temporária, compila com as mesmas opções, executa os três testes, todos os cenários de `exemplos/`, verifica backup e recuperação, compara hashes dos arquivos que devem ser preservados e remove a pasta ao final. Ele tenta usar sanitizadores; se o compilador não os tiver, informa e continua.

## Arquitetura

| Arquivo | Responsabilidade | Dependências principais |
| --- | --- | --- |
| `include/Item.hpp`, `src/Item.cpp` | Objeto de valor com nome, categoria, peso unitário e quantidade. Valida os campos e o produto `peso * quantidade`. | `<string>`, `<stdexcept>`, `<limits>` |
| `include/Inventario.hpp`, `src/Inventario.cpp` | Guarda itens em `map<string, Item>`, mantém `pesoAcumulado` e a capacidade de 20000 g. | `Item`, `Texto`, `<map>`, `<set>`, `<vector>`, `<algorithm>` |
| `include/Personagem.hpp`, `src/Personagem.cpp` | Nome do personagem e seu inventário. | `Inventario`, `Texto` |
| `include/Repositorio.hpp`, `src/Repositorio.cpp` | Única classe que abre arquivos. Salva, carrega, cria backup e recupera o principal ausente. | `Personagem`, `Texto`, `<fstream>`, `<cstdio>`, `<cerrno>` |
| `include/Menu.hpp`, `src/Menu.cpp` | Interface de terminal: lê com `cin`, escreve com `cout` e trata exceções. | `Repositorio`, `Personagem` |
| `include/Texto.hpp` | Funções pequenas compartilhadas: espaços em branco, validação de campo e remoção de CR. | `<string>`, `<cctype>`, `<stdexcept>` |
| `src/main.cpp` | Chama `executarMenu("dados.txt")`. | `Menu` |

As classes de domínio e persistência não usam `cin` nem `cout`. `try`/`catch` fica no menu e nos testes; as classes do sistema usam `throw`.

## Persistência

Formato de texto, uma linha por objeto:

```text
P;nome
I;nome;categoria;peso;quantidade
```

Regras de leitura:

- BOM UTF-8 no início é removido.
- CR de arquivos Windows é removido antes do parsing; linhas vazias entre registros são ignoradas.
- Registro incompleto, tipo desconhecido, número com sobra (`250abc`) ou item repetido no arquivo geram `runtime_error`.
- O personagem é montado em um objeto temporário. Só depois de todo o arquivo ser validado o destino é substituído.
- Se o principal não existir, um backup válido é carregado e renomeado de volta para `dados.txt`.
- Se o principal existir mas estiver inválido, o carregamento falha e o menu desabilita a gravação naquela sessão. O arquivo não é sobrescrito.

Regras de gravação:

1. O conteúdo novo é escrito em `dados.txt.tmp`.
2. O temporário é relido e validado.
3. Se já existir principal, o backup antigo é removido e o principal é renomeado para `dados.txt.bak`.
4. O temporário é renomeado para `dados.txt`.
5. Se a troca final falhar, o backup é renomeado de volta para o principal.

O passo 3 existe porque `std::rename`, no Windows, não substitui um destino existente. Em Linux/macOS a mesma sequência também funciona. Se a renomeação do principal para backup falhar, o principal continua intacto; o backup anterior pode ter sido removido, mas ainda existe uma cópia válida no principal. `dados.txt`, `*.tmp` e `*.bak` estão no `.gitignore`.

Limitações reais:

- Não há `fsync` em C++11. A sequência é uma proteção contra falhas comuns de gravação e renomeação, não uma transação atômica contra queda de energia.
- Após uma falha, `dados.txt.tmp` pode permanecer; ele é descartado na próxima gravação.
- O formato não tem contagem, tamanho nem checksum. Um truncamento no meio de um registro é detectado como registro inválido; um truncamento exatamente no fim de uma linha pode parecer um arquivo válido com menos itens.
- O programa não afirma que o salvamento é totalmente atômico nem infalível.

## Contrato das exceções

| Situação | Exceção | Origem |
| --- | --- | --- |
| Texto vazio, só espaços ou com `;`/quebra de linha | `std::invalid_argument` | `Texto::validarCampo`, usado por `Personagem` e `Inventario` |
| Peso ou quantidade não positivos; produto acima de `INT_MAX` | `std::invalid_argument` | `Item`, `Inventario` |
| Item incompatível, inexistente, quantidade indisponível ou limite de 20000 g excedido | `std::invalid_argument` | `Inventario` |
| Arquivo ilegível, vazio, com registro inválido, duplicado ou número malformado | `std::runtime_error` | `Repositorio` |
| Falha ao abrir, gravar, fechar, remover ou renomear arquivos | `std::runtime_error` | `Repositorio` |

`Repositorio::carregar` também pode propagar `std::invalid_argument` quando os dados do arquivo violam uma regra do domínio (por exemplo, nome vazio ou quantidade negativa). Por isso o menu captura `std::exception`, e não apenas `std::runtime_error`.

Garantias observadas nos testes:

- Operações recusadas do inventário não alteram itens nem `pesoAcumulado`.
- Cópia, atribuição, movimentação e troca mantêm o acumulado coerente; a origem de uma movimentação fica vazia e com peso zero.
- Carregamento inválido não altera o `Personagem` de destino nem o arquivo.
- As falhas testadas de abertura e de criação do backup não alteram o conteúdo do principal; o backup é criado depois da validação do temporário.
- Sem principal e sem backup, `carregar` mantém o objeto recebido; o menu começa com o personagem padrão `Aventureiro`.

## Complexidade

Para `n` itens e `c` categorias:

| Operação | Tempo | Memória adicional |
| --- | --- | --- |
| `Inventario::pesoTotal` | O(1) | O(1) |
| `Inventario::coletar` | O(log n) | O(1) |
| `Inventario::retirar` | O(log n) | O(1) |
| `Inventario::listar` | O(n log n) | O(n) |
| `Inventario::categorias` | O(n log c) | O(c) |
| Cópia de `Inventario` | O(n) | O(n) |
| Movimentação de `Inventario` | O(1) com o alocador padrão | O(1) |
| `Repositorio::salvar` | O(n log n) | O(n), pela listagem ordenada |
| `Repositorio::carregar` | O(n log n) | O(n), pelo mapa e pelo conjunto de nomes |

A capacidade de 20.000 g e a exigência de peso positivo limitam a quantidade de qualquer item a 20.000, então as somas de peso e quantidade cabem em `int`.

## Benchmark

O benchmark construiu 20.000 itens distintos de 1 g e chamou `pesoTotal()` 20.000 vezes. Mesmo programa, mesma máquina, compilado com `-O2 -Wall -Wextra -Werror`. O "antes" usa o commit `6406783`; o "depois" usa a versão atual. Três execuções de cada, em 08/12/2026.

| Operação | Antes | Depois |
| --- | ---: | ---: |
| Construir 20.000 itens | 1,82667–1,90153 s | 0,0118329–0,0151114 s |
| 20.000 chamadas a `pesoTotal()` | 3,84118–3,94313 s | 0,0000225–0,0000230 s |
| Total aproximado | 5,66785–5,84466 s | 0,0118554–0,0151344 s |

Nesta medição, o total ficou aproximadamente 375 a 493 vezes menor. A construção ficou cerca de 121 a 161 vezes mais rápida, e as consultas de peso cerca de 167 mil a 175 mil vezes mais rápidas. Os valores variam entre execuções; os números acima são os medidos, não estimativas.

A melhoria vem de `pesoAcumulado`: antes, cada `coletar` recalculava o peso total para conferir a capacidade (O(n) por chamada, O(n²) para preencher), e cada `pesoTotal()` percorria o mapa. Agora o total é mantido em O(1).

## Resultados reais dos testes

Execução do automatizador em 08/12/2026:

```text
== Compilacao ==
OK: compilou sistema
OK: compilou teste_dominio
OK: compilou teste_interface
OK: compilou teste_persistencia
== Testes diretos ==
OK: testes diretos do dominio
OK: testes da interface
OK: testes de persistencia
== Cenarios do menu ==
OK: cenario1
OK: desempates
OK: limites
OK: entradas_invalidas
OK: sem_arquivo
OK: separador
== Persistencia, backup e recuperacao ==
OK: backup e recuperacao
OK: arquivo_invalido preservado
OK: arquivo_duplicado preservado
OK: arquivo_crlf
== Sanitizadores ==
Sanitizadores indisponiveis neste compilador (falha de compilacao ou link).
RESULTADO: todos os testes passaram
```

Sanitizadores: o GCC 16.2.0 do MSYS2 UCRT64 não conseguiu linkar `-fsanitize=address,undefined` (`cannot find -lasan` e `-lubsan`). O script detecta isso e registra a indisponibilidade; não houve execução com sanitizadores neste ambiente.

O detalhamento dos cenários e o histórico das rodadas anteriores estão em `docs/RESULTADOS_TESTES.txt`.

## Auditoria do OpenCode com Big Pickle

A auditoria foi feita em etapas, com commits independentes e testes antes de cada um. Sugestões aceitas, rejeitadas e modificadas:

| Tema | Decisão | Justificativa |
| --- | --- | --- |
| Peso total O(1) | Aceita | `pesoTotal()` percorria o mapa e `coletar()` recalculava o total; o acumulado elimina o custo O(n) e foi confirmado pelo benchmark. |
| Consistência do acumulado | Aceita e ampliada | Atualização só depois de mutações bem-sucedidas; testes cobrem cópia, atribuição, movimentação e troca. A movimentação foi ajustada para zerar a origem. |
| Validação de texto duplicada | Aceita, com abstração mínima | `Texto.hpp` concentra três funções pequenas, sem hierarquia de classes nem dependência nova. |
| Salvamento com temporário e backup | Aceita | Reduz o risco de perder a versão anterior; a ordem foi adaptada ao Windows, onde `rename` não substitui destino existente. |
| Recuperação automática quando o principal está ausente | Aceita | Um backup válido é promovido a principal; se o principal existe e está corrompido, nada é sobrescrito silenciosamente. |
| Gravação "totalmente atômica" | Rejeitada | C++11 não oferece `fsync` portátil e a sequência de renomeações não garante atomicidade contra queda de energia. A documentação declara a limitação. |
| Checksum ou contador no formato para detectar truncamento | Rejeitada nesta versão | Exigiria mudar o formato e ainda não cobriria todos os casos sem versão obrigatória; a limitação foi avaliada e documentada. |
| Sobrescrever automaticamente o principal corrompido usando o backup | Rejeitada | Seria uma troca silenciosa. O menu informa o erro e desabilita a gravação na sessão. |
| Injetar falha criando diretório com API não padrão | Rejeitada | O teste ficaria dependente de API fora da biblioteca padrão. Foram usados pasta inexistente e, no Windows, arquivo aberto durante a renomeação. |
| Sanitizadores | Não disponíveis no ambiente | O compilador não tem as bibliotecas `asan`/`ubsan`; o script tenta e informa, em vez de declarar sucesso inexistente. |
| Testes em pasta isolada | Aceita | Evita criar `dados.txt`, `.tmp` ou `.bak` no projeto e impede contaminação entre cenários. |

## Pendências para revisão do estudante

- A seção "Evolução" do `README.md` ainda diz que a substituição por arquivo temporário não foi implementada. Isso ficou desatualizado com a Etapa 7, mas a seção é protegida e não foi editada.
- A seção "Como usei a IA" do `README.md` diz que não há registro de uso do OpenCode. A auditoria com OpenCode/Big Pickle está registrada aqui e em `docs/REVISAO.md`; a seção pessoal deve ser revista pelo estudante.
- `DESCRICAO.md` não foi alterado. Se ele mencionar que o salvamento é direto ou que não há backup, a descrição precisa ser atualizada pelo estudante.
- O benchmark foi um programa separado, não faz parte do automatizador. Os números são de uma máquina e variam com o ambiente.
- A recuperação após falha da última renomeação (`dados.txt.tmp` para `dados.txt`) não tem um teste automatizado que force exatamente esse ponto; os testes cobrem falha de abertura, falha ao criar backup e recuperação a partir do backup.
