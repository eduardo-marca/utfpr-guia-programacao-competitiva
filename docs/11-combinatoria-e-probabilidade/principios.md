# Princípios de contagem

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Princípio da casa dos pombos

Ao distribuir `N` objetos em `K` caixas, alguma caixa recebe pelo menos:

$$
\left\lceil \frac{N}{K} \right\rceil
$$

objetos.

Exemplo: entre 13 pessoas, ao menos duas fazem aniversário no mesmo mês, pois existem apenas 12 meses.

### Escolhendo as caixas

A parte difícil é definir o que são “pombos” e “casas”.

| Objetos | Caixas | Conclusão |
|---|---|---|
| 13 pessoas | meses de aniversário | duas compartilham um mês |
| 11 inteiros | restos módulo 10 | dois têm o mesmo resto |
| `n + 1` números em `[1, 2n]` | pares `{1,2}`, `{3,4}`, ... | dois números diferem no máximo 1 |

No último exemplo, os pares consecutivos são as caixas. Não basta dizer que os números estão no intervalo: a escolha das categorias deve produzir exatamente a propriedade desejada.

### Casa dos pombos com restos

Entre `K + 1` prefix sums, sempre existem dois com o mesmo resto módulo `K`. A diferença entre eles é divisível por `K`, logo o subvetor correspondente possui soma múltipla de `K`.

Essa prova explica a solução de problemas que usam [prefix sums](../03-tecnicas-fundamentais/prefixos.md) e frequências de restos.

!!! dica "Para provar existência"
    O princípio normalmente mostra que um objeto existe, mas não o encontra. Em algoritmos, guarde a primeira ocorrência de cada caixa para localizar o par ou subvetor quando a colisão aparecer.

### Permutação circular

Em uma mesa redonda, rotações representam o mesmo arranjo. Podemos fixar uma pessoa e ordenar as demais:

$$
(n-1)!
$$

Se reflexões também são consideradas iguais — por exemplo, colares que podem ser virados — normalmente dividimos por 2, obtendo $(n-1)!/2$ para `n > 2`. Não faça essa divisão em uma mesa comum: sentar à esquerda ou à direita de alguém produz disposições diferentes.

### Escolhas sem adjacência

Quantas strings binárias de tamanho `n` têm exatamente `k` uns, sem dois uns consecutivos?

Coloque primeiro os `k` uns, que criam `k-1` separações obrigatórias. Depois escolha as posições adicionais entre os espaços disponíveis. O resultado é:

$$
\binom{n-k+1}{k}
$$

Por exemplo, para `n=5` e `k=2`, a resposta é $\binom{4}{2}=6$. Esse método de “reservar espaços” é útil em strings, posições em uma reta e seleções com distância mínima.

Outra forma de pensar para chegar na fórmula, é primeiro colocar os `n-k` zeros da string, e adicionar os `k` uns nos `n-k+1` espaços formados antes, entre, e depois dos zeros. Cada espaço só pode ser ocupado um único `1` porque dois uns não podem ser adjacentes.

Para identidades e cálculo eficiente de $\binom{n}{k}$, siga para [Coeficientes Binomiais](binomiais.md).
