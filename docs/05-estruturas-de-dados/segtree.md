# Árvore de segmentos (segment tree)

<!-- animacao:segtree antes:cod-segtree -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Uma consulta passo a passo

Vamos calcular a soma no intervalo `[2, 6]` do vetor `[2, 1, 3, 4, 5, 2, 6, 1]`. Não precisamos visitar todas as folhas; basta decompor a consulta em nós cujos segmentos já estão completamente dentro do intervalo.

```text
Consulta: [2, 6]

[0, 7]  cruza a consulta                 → dividir
├─ [0, 3] cruza a consulta                → dividir
│  ├─ [0, 1] está fora                    → ignorar
│  └─ [2, 3] está totalmente dentro       → usar 7
└─ [4, 7] cruza a consulta                → dividir
   ├─ [4, 5] está totalmente dentro       → usar 7
   └─ [6, 7] cruza a consulta             → dividir
      ├─ [6, 6] está totalmente dentro    → usar 6
      └─ [7, 7] está fora                 → ignorar

Resposta: 7 + 7 + 6 = 20
```

Em cada nó, há três casos:

| Relação entre o nó `[l, r]` e a consulta `[ql, qr]` | Ação |
|---|---|
| Sem interseção | Retornar o elemento neutro. |
| Intervalo do nó inteiramente contido | Usar o valor já armazenado no nó. |
| Interseção parcial | Consultar os dois filhos e combinar as respostas. |

Para soma, o elemento neutro é `0`, pois `x + 0 = x`. Essa escolha é essencial: segmentos fora da consulta não podem alterar a resposta.

### Roteiro de implementação e depuração

Antes de submeter, confira este roteiro:

1. Defina claramente se os intervalos do enunciado são inclusivos ou semiabertos.
2. Escreva a função `merge` e o elemento neutro antes da recursão.
3. Verifique se cada folha recebe a informação correta.
4. Após uma atualização, recalcule todos os ancestrais no caminho até a raiz.
5. Teste consultas de um único elemento, do vetor inteiro e fora do intervalo relevante.
6. Teste `n = 1`, valores repetidos e valores negativos quando o problema permitir.

Para depurar, um vetor pequeno é melhor que uma entrada aleatória grande. Por exemplo, após cada atualização, compare algumas consultas com a resposta calculada por um laço simples.

### Erros comuns

#### Escolher o neutro errado

O caso de “sem interseção” participa da combinação. Para mínimo, use `+INF`; para máximo, `-INF`; para soma e XOR, `0`.

#### Misturar intervalos inclusivos e semiabertos

Este capítulo usa `[left, right]`. Se você preferir `[left, right)`, ajuste consistentemente a construção, as consultas e os testes de sobreposição.

#### Esquecer de recalcular o pai

Depois de mudar uma folha, todo ancestral precisa receber novamente o resultado de `merge(filho_esquerdo, filho_direito)`.

#### Usar segtree quando uma solução simples basta

Se não há atualizações, prefix sums, sparse table ou uma solução offline podem ser mais simples. A árvore de segmentos é poderosa, mas não deve ser automática.

#### Não provar o que o nó guarda

Em uma adaptação, escreva uma frase como: “`tree[p]` guarda o máximo subvetor do segmento `[l, r]`”. Se não for possível explicar como dois filhos produzem essa informação, o `merge` provavelmente está incompleto.
