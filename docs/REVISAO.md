# Revisão técnica da Unidade 3

Revisão da versão da etapa `08-excecoes`, antes das correções. Os números de linha abaixo são dessa versão, não da final. Nenhum desses achados depende de dados pessoais.

| Prioridade | Arquivo/linha | Problema e evidência | Decisão implementada |
|---|---|---|---|
| Alta | `src/Inventario.cpp:11`, `src/Personagem.cpp:6` | Nomes e categorias aceitam `;`, que é também o delimitador. Teste real: item `Poc;ao` foi salvo, mas o programa não conseguiu recarregar o arquivo. | Etapa 10: rejeitar separador e quebras de linha antes de alterar objetos. |
| Alta | `src/Repositorio.cpp:41` | A leitura por `>>` aceitava `250abc` como 250. Teste real: arquivo adulterado resultou em 500 g em vez de erro. | Etapa 11: exigir consumo integral do campo numérico; preservar o arquivo inválido. |
| Média | `src/Menu.cpp:17` (chamada de `stoi`) | `stoi` pode lançar exceções com texto técnico (`stoi`), pouco útil para quem digita uma letra ou um valor fora de faixa. | Etapa 12: converter para mensagem de entrada inválida em português, na interface. |
| Média | `src/Repositorio.cpp:11` | A gravação abre o arquivo diretamente e o trunca. Uma falha durante a escrita pode perder a versão anterior. Esta é uma análise estática, não uma falha simulada em disco. | Etapa 7: implementados arquivo temporário, releitura de validação, backup `.bak` e recuperação. A sequência foi adaptada ao Windows. Resta a limitação de não haver `fsync`, documentada em `docs/TECNICO.md`. |

## Cenários propostos

- Entrada alfabética no menu e no peso; retirada inválida; limite excedido.
- Sem arquivo: começar vazio e criar arquivo ao sair.
- Dois processos consecutivos: gravar e recarregar os mesmos objetos.
- Campos com ponto e vírgula: rejeitar sem alterar o inventário.
- Arquivo fictício com número malformado: informar erro, seguir executando, não sobrescrever.

Os testes foram executados no ambiente Linux com g++ 14.2.0. Consulte [RESULTADOS_TESTES.txt](RESULTADOS_TESTES.txt) para os resultados reais. O script `testes/executar_testes.ps1` repete os testes no Windows e foi executado com g++ 16.2.0; consulte também [TECNICO.md](TECNICO.md).

## Segunda revisão — versão após a etapa 13

- `src/Repositorio.cpp:45` (versão 13): antes da correção, duas linhas com o mesmo nome eram empilhadas em silêncio, embora o formato exija uma linha por objeto. A etapa 15 usa um `set` para detectar o registro duplicado.
- `src/Repositorio.cpp:31–34` (versão 13): arquivo com final de linha CRLF lido em Linux deixava `\r` no nome do personagem e falhava na validação. A etapa 16 remove somente o CR final antes do parsing.
- `src/Menu.cpp`: a etapa 17 deixa a ocupação visual e o aviso de salvamento desativado mais claros. Nenhuma regra do inventário foi alterada.
- A Etapa 7 substituiu o salvamento direto por temporário, backup e recuperação. A limitação restante é a ausência de `fsync`/atomicidade total; detalhes em `docs/TECNICO.md`.

## Terceira revisão — proteção do salvamento (Etapa 7)

- **Gravação direta:** `salvar` truncava o principal antes de escrever. Agora grava em `dados.txt.tmp`, relê o temporário para validar e só então troca os arquivos.
- **Windows:** `std::rename` não substitui um destino existente. O principal é movido para `dados.txt.bak` antes de o temporário virar principal; se a última troca falhar, o backup é restaurado.
- **Principal ausente:** se não existir `dados.txt` e houver backup válido, o backup é carregado e promovido a principal.
- **Principal corrompido:** o carregamento falha, o menu desabilita a gravação naquela sessão e o arquivo é preservado. Não há sobrescrita silenciosa.
- **Testes:** `testes/persistencia.cpp` cobre backup, recuperação, arquivo corrompido preservado, pasta inexistente e, no Windows, falha de renomeação com o principal aberto. O automatizador também compara hashes dos arquivos que devem permanecer intactos.
- **Limitação:** não há `fsync` portátil em C++11, então a proteção não é uma transação atômica contra queda de energia. O formato também não detecta truncamento em fronteira de linha.
- **Auditoria OpenCode/Big Pickle:** sugestões aceitas, rejeitadas, modificadas e justificativas estão em [`TECNICO.md`](TECNICO.md#auditoria-do-opencode-com-big-pickle).

## Validação local em Windows

O script de testes foi executado com G++ 16.2.0 e aprovou todos os cenários das Unidades 2 e 3, incluindo os testes diretos do domínio, a interface e a persistência. Os resultados foram acrescentados ao registro de testes. Os sanitizadores não estavam disponíveis nesse compilador; o script detecta e informa isso.
