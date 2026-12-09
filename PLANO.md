# Plano de implementação

## Unidade 2

1. Criar `Item`, `Inventario` e `Personagem`, com cabeçalhos em `include/` e implementações em `src/`. `Item` possui `operator<` que compara peso total (decrescente), depois nome (crescente). `Inventario` usa `map<string, Item>` para localizar itens pelo nome, `set<string>` para reunir categorias sem repetição e `vector<Item>` com `sort` para produzir a listagem. `Personagem` possui nome e inventário. As classes não escrevem na tela. Testar a compilação com uma interface inicial de status e saída.
2. Completar o menu (`Menu.hpp`, `Menu.cpp`, `main.cpp`), com leitura por linha, validação dos dados e mensagens de erro. Criar cenários de entrada em `exemplos/` e documentar execução. Testar empilhamento, limite de peso, retirada, categorias, ordenação e entradas inválidas.

## Unidade 3

1. Acrescentar regras de persistência ao `AGENTS.md`. Criar `Repositorio.hpp` e `Repositorio.cpp`, responsáveis por salvar e carregar `dados.txt`. Registrar o personagem em `P;nome` e cada item em `I;nome;categoria;peso;quantidade`. O menu chama o repositório na inicialização e no encerramento. Ausência do arquivo inicia o personagem padrão com inventário vazio. O arquivo de dados é ignorado pelo Git.
2. Trocar retornos booleanos de erro por `invalid_argument` e erros de arquivo por `runtime_error`. Deixar `try/catch` somente no menu. Validar conversões numéricas e manter o menu após entradas ruins.
3. Revisar sem editar, criar cenários de teste e corrigir, em commits distintos, pelo menos dois problemas reais identificados. Repetir a compilação e os testes.

Comando de compilação em todas as etapas de código: `g++ -std=c++11 -Wall -Wextra -Werror src/*.cpp -Iinclude -o sistema`.
