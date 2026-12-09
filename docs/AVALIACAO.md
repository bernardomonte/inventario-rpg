# Roteiro de avaliação

O projeto tem duas versões do mesmo repositório. Selecione a tag `unidade-2` para a entrega da Unidade 2 e `unidade-3` para a versão final. No GitHub, o seletor de branches/tags permite abrir ambas; a comparação entre tags mostra a evolução. A branch `main` contém a Unidade 3.

| Unidade | Requisito | Evidência |
| --- | --- | --- |
| 2 | Descrição e planejamento | `DESCRICAO.md`, `PLANO.md` e commits anteriores ao código |
| 2 | Classes e encapsulamento | `Item`, `Inventario`, `Personagem` |
| 2 | `map`, `set`, `vector`, `sort`, `operator<` | `src/Inventario.cpp`, `src/Item.cpp` |
| 2 | Interface separada | `src/Menu.cpp` |
| 2 | Exemplos | `cenario1.txt`, `limites.txt`, `desempates.txt` |
| 3 | Persistência | `src/Repositorio.cpp`, `include/Repositorio.hpp` |
| 3 | Salvamento seguro | `src/Repositorio.cpp` (temporário, backup e recuperação), `testes/persistencia.cpp` |
| 3 | Exceções | `src/Inventario.cpp`, `src/Personagem.cpp`, `src/Repositorio.cpp`; tratamento em `src/Menu.cpp` |
| 3 | Revisão e correções | `docs/REVISAO.md`, histórico e cenários adicionais |
| 3 | Testes | `exemplos/`, `testes/dominio.cpp`, `testes/interface.cpp`, `testes/persistencia.cpp`, `testes/executar_testes.ps1` |
| 3 | Documentação técnica | `docs/TECNICO.md` (arquitetura, exceções, complexidade, benchmark e auditoria) |

## Demonstração sugerida

1. Abrir a tag da Unidade 2 e rodar `cenario1.txt`.
2. Mostrar o `map` por nome e o `sort` no vetor, além das categorias únicas.
3. Abrir a tag da Unidade 3 e rodar `persistencia_criar.txt` e `persistencia_carregar.txt` sem apagar o arquivo entre as execuções.
4. Rodar `entradas_invalidas.txt` em uma pasta sem dados anteriores.
5. Copiar `arquivo_duplicado.txt` para `dados.txt` e executar `sem_arquivo.txt`; o arquivo deve permanecer intacto.
6. Rodar `persistencia_criar.txt` duas vezes (ou `persistencia_criar.txt` e depois `persistencia_carregar.txt`) para criar `dados.txt.bak`, apagar `dados.txt` e rodar `sem_arquivo.txt`; o backup deve ser recuperado.
7. Executar `powershell -ExecutionPolicy Bypass -File testes\executar_testes.ps1` para repetir a suíte completa em uma pasta temporária.

Os exemplos e os arquivos de dados são fictícios. O código do sistema não depende de bibliotecas externas. Os testes de domínio usam `assert` e exercitam as classes sem interface.
