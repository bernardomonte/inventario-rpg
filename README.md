# Inventário de RPG

Atividades das Unidades 2 e 3 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Sistema de terminal para controlar itens, categorias e peso de um personagem fictício. A descrição completa está em `DESCRICAO.md`.

## Versões para avaliação

- **Unidade 2 — tag `unidade-2`:** sistema em memória, classes, STL, menu e exemplos iniciais.
- **Unidade 3 — tag `unidade-3` e branch `main`:** evolução do mesmo sistema com persistência, exceções e revisão.

No GitHub, selecione a tag correspondente no seletor de versões. O [roteiro de avaliação](docs/AVALIACAO.md) relaciona os requisitos aos arquivos, a [revisão técnica](docs/REVISAO.md) registra os defeitos e as correções e a [documentação técnica](docs/TECNICO.md) descreve arquitetura, exceções, complexidade, benchmark e auditoria. O [registro de testes](docs/RESULTADOS_TESTES.txt) contém os resultados das validações em Windows e Linux.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA
├── README.md       este arquivo
├── docs/           avaliação, revisão, documentação técnica e resultados
├── exemplos/       arquivos de entrada para testar
├── testes/         testes e automatizador PowerShell
├── include/        um .hpp por classe
└── src/            um .cpp por classe, mais a interface
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra -Werror src/*.cpp -Iinclude -o sistema
./sistema
```

No Windows, use `-o sistema.exe` e execute `.\sistema.exe` no PowerShell. Para testar com entrada redirecionada: `cmd /c "sistema.exe < exemplos\cenario1.txt"`. Em Linux/macOS: `./sistema < exemplos/cenario1.txt`. O cenário 1 deve terminar com Luna carregando 2000 g; `limites.txt` testa a capacidade máxima e retiradas inválidas.

## Persistência e testes (Unidade 3)

`dados.txt` é criado ao sair e carregado ao iniciar. O registro `P;nome` contém o personagem e `I;nome;categoria;peso;quantidade` contém cada item. A ausência do principal e do backup inicia um inventário vazio. Nomes e categorias não podem conter ponto e vírgula. Se o arquivo não puder ser carregado, o menu informa o erro e não sobrescreve o arquivo naquela sessão.

A gravação usa três nomes: `dados.txt` (principal), `dados.txt.tmp` (temporário) e `dados.txt.bak` (backup da versão anterior). O programa grava o temporário, relê o conteúdo para validá-lo e só então troca os arquivos. Como `std::rename` não substitui um destino existente no Windows, o principal é movido para o backup antes de o temporário virar principal; em Linux/macOS a mesma sequência também funciona. Se a troca falhar, o backup é restaurado. Se o principal estiver ausente e o backup for válido, o carregamento recupera o backup e o renomeia de volta para `dados.txt`. Um principal corrompido não é trocado silenciosamente: o carregamento falha e o menu desabilita a gravação naquela sessão. Se a gravação falhar, os dados antigos continuam disponíveis no principal ou no backup; um `dados.txt.tmp` pode sobrar e é descartado na próxima gravação.

Execute os testes em uma pasta de teste, sem dados reais. Antes de cada cenário independente, remova `dados.txt` (no PowerShell: `Remove-Item dados.txt -ErrorAction SilentlyContinue`; no Linux/macOS: `rm -f dados.txt`). Use o redirecionamento descrito acima, trocando o nome do cenário.

| Cenário | Resultado esperado |
| --- | --- |
| `cenario1.txt` | Luna, 2000 g, itens empilhados e ordenados |
| `desempates.txt` | Ordenação em empate, incompatibilidade, overflow e categorias removidas |
| `limites.txt` | Recusa excesso de peso e retirada inválida; termina vazio |
| `entradas_invalidas.txt` | Mensagens de erro; continua e termina com 500 g |
| `sem_arquivo.txt` | Aventureiro, inventário e categorias vazios, 0 g |
| `separador.txt` | Rejeita ponto e vírgula em nome/categoria; 0 g |
| `persistencia_criar.txt` seguido de `persistencia_carregar.txt` | Sem apagar `dados.txt` entre eles: restaura Luna e 2000 g |
| `arquivo_invalido.txt` | Copie esse cenário fictício para `dados.txt` e rode `sem_arquivo.txt`; informa número inválido e preserva o arquivo original |
| `arquivo_duplicado.txt` | Copie para `dados.txt`; rejeita duas linhas de mesmo item e preserva o arquivo |
| `arquivo_crlf.txt` | Copie para `dados.txt`; carrega Luna com 500 g, mesmo em Linux |

### Teste direto das classes (sem menu)

```bash
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/dominio.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp -o teste_dominio
./teste_dominio
```

No Windows, use `-o teste_dominio.exe` e `.\teste_dominio.exe`. O teste usa `assert` e imprime `OK: testes diretos do dominio` se todas as verificações passarem. Execute os testes de arquivo em pasta isolada.

### Teste da interface (menu)

```bash
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/interface.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp src/Repositorio.cpp src/Menu.cpp -o teste_interface
./teste_interface
```

No Windows, use `-o teste_interface.exe` e `.\teste_interface.exe`. O teste usa um arquivo temporário `teste_interface_dados.txt` e o remove ao final. Ele verifica entrada CRLF, textos vazios, opções e números inválidos, EOF, alinhamento da listagem e pontuação das mensagens.

### Teste de persistência (arquivo)

```bash
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude testes/persistencia.cpp src/Item.cpp src/Inventario.cpp src/Personagem.cpp src/Repositorio.cpp -o teste_persistencia
./teste_persistencia
```

No Windows, use `-o teste_persistencia.exe` e `.\teste_persistencia.exe`. O teste usa `teste_persistencia_dados.txt`, `teste_persistencia_dados.txt.tmp` e `teste_persistencia_dados.txt.bak`, e os remove ao final. Ele verifica BOM, CRLF, linhas vazias, registros inválidos, duplicados, números malformados, criação do backup, recuperação quando o principal está ausente, preservação de arquivo corrompido e falha de gravação com os dados antigos intactos. No Windows, também simula a falha de renomeação mantendo o principal aberto.

### Automatizador de testes (Windows)

```powershell
powershell -ExecutionPolicy Bypass -File testes\executar_testes.ps1
```

O script compila o sistema e os três testes com `-std=c++11 -Wall -Wextra -Werror`, executa os testes e todos os cenários de `exemplos/` em uma pasta temporária, confere o backup e a recuperação e remove a pasta ao final. Ele também tenta compilar com sanitizadores; se o compilador não os tiver, informa e continua. Para usar outro compilador: `-Compilador "C:\msys64\ucrt64\bin\g++.exe"`.

Limitações conhecidas: a troca de arquivos é uma sequência de operações do sistema de arquivos, não uma transação atômica com `fsync`; uma queda de energia em um momento desfavorável ainda pode exigir a recuperação pelo backup. O formato não tem contagem, tamanho ou checksum, então um arquivo truncado exatamente no fim de uma linha pode parecer válido, apenas com menos itens. Um truncamento no meio de um registro é detectado como registro inválido.

Arquitetura, contrato das exceções, complexidades, benchmark e registro da auditoria estão em [`docs/TECNICO.md`](docs/TECNICO.md).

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

## Evolução

Registro técnico elaborado com apoio da IA a partir do código, da revisão e dos resultados de teste.

### Arquivo

- **Objetivo do pedido:** salvar os dados ao sair e recuperá-los ao iniciar, com uma classe separada e arquivo de texto delimitado por ponto e vírgula.
- **Conferência técnica:** `Repositorio::salvar()` usa `ofstream` para escrever `P;nome` e `I;nome;categoria;peso;quantidade`. `Repositorio::carregar()` usa `ifstream`, `getline` e `istringstream` para reconstruir o personagem. Quando o arquivo não existe, o inventário começa vazio; na presença de dados inválidos, o estado só é substituído depois de uma leitura válida. Os cenários de persistência verificam a recuperação de Luna com 2000 g.

### Exceções

- **Objetivo do pedido:** substituir falhas indicadas por `bool` por exceções e manter o menu disponível diante de entradas inválidas.
- **Conferência técnica:** `Inventario::coletar()` rejeita valores inválidos e excesso de peso; `Inventario::retirar()` rejeita itens inexistentes e quantidades inválidas. A classe `Repositorio` lança `runtime_error` para falhas de arquivo. Os blocos `try`/`catch` de `Menu.cpp` recebem os erros e exibem mensagens; a entrada numérica é validada antes de modificar o inventário. Os testes de entradas inválidas verificam a continuidade do programa.

### Revisão

- **Problemas encontrados e corrigidos:** a revisão identificou que um nome com `;` poderia ser gravado e depois impedir a leitura. Também identificou que um peso como `250abc` era interpretado como 250. As correções rejeitam delimitadores nos campos de texto e exigem a leitura integral dos números. Os dois defeitos foram reproduzidos nos testes da IA antes das correções; os respectivos ajustes foram organizados em etapas separadas.
- **Problema mantido:** o salvamento abre diretamente o arquivo de destino. Uma interrupção durante a escrita pode comprometer o conteúdo anterior. Não foi implementada substituição transacional por arquivo temporário, para manter o escopo e a portabilidade do trabalho. Essa limitação está documentada na revisão técnica.

### Segunda revisão e validação final

A segunda revisão acrescentou verificações para registros duplicados e finais de linha CRLF. O carregamento passou a rejeitar itens repetidos no arquivo e aceitar dados produzidos no Windows e no Linux. A interface recebeu uma barra de ocupação e avisos de salvamento desativado. Os cenários de regressão e o teste direto das classes passaram no Windows com G++ 16.2.0, além dos testes registrados em Linux. A documentação de avaliação indica onde encontrar cada requisito nas tags `unidade-2` e `unidade-3`.
