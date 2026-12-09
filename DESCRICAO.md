# Descrição do sistema do trabalho:

## Conceito:

Inventário de RPG: sistema de terminal para controlar os itens carregados por um personagem fictício. Permite acompanhar o peso da mochila e agrupar itens iguais.

## O que o sistema contém:

* Personagem: nome e inventário, com limite de 20 kg.
* Item: nome, categoria, peso unitário em gramas e quantidade.

## O que dá para fazer:

* 1: alterar o nome do personagem.
* 2: coletar item, informando nome, categoria, peso e quantidade.
* 3: retirar (usar ou descartar) uma quantidade de um item.
* 4: listar itens por peso total, do maior para o menor.
* 5: listar categorias existentes.
* 6: mostrar nome, peso ocupado e capacidade restante.
* 0: sair.

## Regras:

Itens iguais podem ser empilhados. O peso total não pode passar de 20000 g. Peso unitário e quantidade são inteiros positivos. Não é permitido retirar mais unidades que as existentes.

## Quando algo dá errado:

A operação é recusada com uma mensagem. O menu continua disponível. Um inventário vazio mostra uma mensagem apropriada.

## Classes que eu imagino:

* Item: representa os dados de um item.
* Inventario: controla os itens, o peso e as operações.
* Personagem: guarda o nome e o inventário.

## Exemplo de uso:

Coletar duas poções de 250 g resulta em 500 g ocupados. Retirar uma deixa uma poção e 250 g ocupados.

