---
title: "Two stamps"
description: "Editorial em português de Two stamps, do AtCoder Beginner Contest 487."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Two stamps

<!-- editorial:abc487/d -->

## Enunciado resumido

Numa grade infinita toda branca, temos um carimbo formado por $N$ células, o conjunto $S$. Uma operação escolhe um deslocamento $(k^r, k^c)$ de inteiros quaisquer e pinta de preto as células de $S$ deslocadas por ele. Com *no máximo duas* operações, queremos que as células pretas sejam exatamente as $M$ células de um conjunto $T$. Imprima a quantidade de operações e os deslocamentos, ou $-1$ se for impossível. Qualquer resposta válida é aceita, e não é preciso minimizar as operações.

**Limites:** $1 \le N, M \le 2 \cdot 10^5$; coordenadas de $1$ a $10^6$; não há células repetidas em $S$ nem em $T$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com *uma* operação só, como você descobriria o deslocamento sem testar vários?

??? dica "Dica 2"

    Olhe para a primeira célula preta de $T$, lendo linha por linha. Qual célula do carimbo a pintou?

??? dica "Dica 3"

    Isso determina um dos carimbos. Qual célula de $T$ determina o outro?

## Solução

Ordene as células como na leitura de um texto: primeiro pela linha e, em caso de empate, pela coluna. Essa é a *ordem lexicográfica*, a mesma que o C++ usa para `pair`.

**Observação 1: deslocar não muda a ordem.** Se $p < q$, então $p + k < q + k$ para todo deslocamento $k$. Portanto, a menor célula do carimbo deslocado é $\min S + k$, e a maior é $\max S + k$.

**Observação 2: os extremos de $T$ determinam tudo.** Suponha que exista uma solução com deslocamentos $k_1 \le k_2$, também em ordem lexicográfica (se houve uma só operação, repita-a: $k_1 = k_2$). A menor célula pintada vem do primeiro carimbo e a maior vem do segundo:

$$
\min T = \min S + k_1, \qquad \max T = \max S + k_2.
$$

Ou seja, só há um candidato:

$$
k_1 = \min T - \min S, \qquad k_2 = \max T - \max S.
$$

Calculamos os dois e verificamos se a união dos carimbos é igual a $T$. Se for, imprimimos $k_1$ e $k_2$. Se não for, a resposta é $-1$, porque qualquer solução teria que ser essa.

**Verificação.** Os dois carimbos deslocados continuam ordenados, então `set_union` faz a união em tempo linear, sem repetir as células comuns. Depois é só comparar o resultado com $T$ ordenado.

**Por que as ideias ingênuas falham.** Testar todos os deslocamentos que levam uma célula de $S$ a uma de $T$ dá até $N \cdot M$ candidatos. Uma ideia melhor, mas errada, é achar $k_1$ pelo mínimo e depois alinhar $\min S$ com a menor célula de $T$ *que sobrou*. O exemplo a seguir mostra o problema: a menor célula do segundo carimbo pode já ter sido pintada pelo primeiro.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Em ordem, $S = \{(1,2), (2,1), (2,3)\}$ e $T = \{(1,3), (2,2), (2,4), (3,1), (3,3)\}$. Então

    $$
    k_1 = (1,3) - (1,2) = (0, 1), \qquad k_2 = (3,3) - (2,3) = (1, 0).
    $$

    Na figura, as células de $T$ mostram quais carimbos as pintam.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc487/d-1.svg){ .diagrama }
    </figure>

    A união é exatamente $T$. A célula $(2,2)$ é a menor do segundo carimbo, mas foi pintada também pelo primeiro. Depois do primeiro carimbo, a menor célula que sobra é $(3,1)$. Alinhar $\min S = (1,2)$ com ela daria o deslocamento $(2, -1)$, que pinta $(4, 0)$, fora de $T$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N + M \log M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Two stamps"
--8<-- "editoriais/abc487/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Alinhar o segundo carimbo com a menor célula restante, como visto acima.

    -   Verificar só se os carimbos cobrem $T$. Eles também não podem pintar nada fora de $T$.

    -   Tentar tratar à parte o caso de uma operação. Não é preciso: nele $k_1 = k_2$, e repetir o mesmo carimbo não muda nada.

    -   Misturar critérios, como a menor linha com a menor coluna. O par (menor linha, menor coluna) pode nem ser uma célula do conjunto.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/algoritmos.md) (ordenação e algoritmos da STL) e [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).

**Testes:** um verificador que pinta as células, nos 3 exemplos oficiais e em 20000 casos aleatórios pequenos, comparando a existência de resposta com a tentativa de todos os pares de deslocamentos; e um caso com $N = 10^5$ e $M = 2 \cdot 10^5$. Sem envio ao juiz.
