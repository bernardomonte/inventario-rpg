# Inventário de RPG

Atividades das Unidades 2 e 3 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Sistema de terminal para controlar itens, categorias e peso de um personagem fictício. A descrição completa está em `DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA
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

## Persistência e testes (Unidade 3)

`dados.txt` é criado ao sair e carregado ao iniciar. O registro `P;nome` contém o personagem e `I;nome;categoria;peso;quantidade` contém cada item. A ausência do arquivo inicia um inventário vazio. Nomes e categorias não podem conter ponto e vírgula. Se o arquivo não puder ser carregado, o menu informa o erro e não sobrescreve o arquivo naquela sessão.

Execute os testes em uma pasta de teste, sem dados reais. Antes de cada cenário independente, remova `dados.txt` (no PowerShell: `Remove-Item dados.txt -ErrorAction SilentlyContinue`; no Linux/macOS: `rm -f dados.txt`). Use o redirecionamento descrito acima, trocando o nome do cenário.

| Cenário | Resultado esperado |
| --- | --- |
| `cenario1.txt` | Luna, 2000 g, itens empilhados e ordenados |
| `limites.txt` | Recusa excesso de peso e retirada inválida; termina vazio |
| `entradas_invalidas.txt` | Mensagens de erro; continua e termina com 500 g |
| `sem_arquivo.txt` | Aventureiro, inventário e categorias vazios, 0 g |
| `separador.txt` | Rejeita ponto e vírgula em nome/categoria; 0 g |
| `persistencia_criar.txt` seguido de `persistencia_carregar.txt` | Sem apagar `dados.txt` entre eles: restaura Luna e 2000 g |
| `arquivo_invalido.txt` | Copie esse cenário fictício para `dados.txt` e rode `sem_arquivo.txt`; informa número inválido e preserva o arquivo original |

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
