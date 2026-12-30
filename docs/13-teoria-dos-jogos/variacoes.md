# Variações de Nim

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Por que Sprague–Grundy não basta no misère

O teorema de Sprague–Grundy classifica jogos sob condição normal. Em misère, trocar a base terminal muda a equivalência entre uma posição e uma pilha de Nim, principalmente perto do fim do jogo.

Para uma única componente pequena, uma DP `P/N` misère costuma bastar. Para uma soma de subgames misère gerais, não existe uma regra universal tão simples quanto o XOR de Grundy numbers; analise a estrutura específica ou procure um resultado conhecido da variante.

!!! cuidado "Não inverta simplesmente a resposta"
    Um jogo misère não é obtido trocando `N` por `P` em toda tabela normal. Apenas a condição terminal é invertida; as transições propagam essa mudança de forma não trivial.
