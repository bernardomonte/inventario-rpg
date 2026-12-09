# Descrição do sistema

## Nome e ideia

Inventário de RPG: sistema de terminal para controlar os itens carregados por um personagem fictício. Permite acompanhar o peso da mochila e agrupar itens iguais.

## O que o sistema guarda

- Personagem: nome e inventário, com limite de 20 kg.
- Item: nome, categoria, peso unitário em gramas e quantidade.

## O que dá para fazer

- 1: alterar o nome do personagem.
- 2: coletar item, informando nome, categoria, peso e quantidade.
- 3: retirar (usar ou descartar) uma quantidade de um item.
- 4: listar itens por peso total, do maior para o menor.
- 5: listar categorias existentes.
- 6: mostrar nome, peso ocupado e capacidade restante.
- 0: sair.

## Regras

O nome identifica o item e diferencia maiúsculas de minúsculas. Itens de mesmo nome só podem ser empilhados se categoria e peso unitário forem iguais. Quando a quantidade chega a zero, o item é removido. O nome inicial do personagem é Aventureiro. Nomes e categorias não podem ser vazios ou conter apenas espaços. Empates na listagem são resolvidos pelo nome em ordem crescente. A lista de categorias é única, em ordem alfabética, e reflete somente os itens presentes. O peso total não pode passar de 20000 g. Peso unitário e quantidade são inteiros positivos. Não é permitido retirar mais unidades que as existentes.

## Quando algo dá errado

A operação é recusada com uma mensagem, sem modificar o inventário. Texto no lugar de um número ou número fora da faixa também é recusado. Se a entrada terminar, o programa encerra normalmente. O menu continua disponível. Um inventário vazio mostra uma mensagem apropriada.

## Classes que eu imagino

- Item: representa os dados de um item.
- Inventario: controla os itens, o peso e as operações.
- Personagem: guarda o nome e o inventário.

## Exemplo de uso

Coletar duas poções de 250 g resulta em 500 g ocupados. Retirar uma deixa uma poção e 250 g ocupados.
