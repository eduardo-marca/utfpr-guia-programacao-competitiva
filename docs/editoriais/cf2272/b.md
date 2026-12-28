---
title: "Frogs Jump"
description: "Editorial em português de Frogs Jump, do Codeforces Round 1130 (Div. 2)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Frogs Jump

<!-- editorial:cf2272/b -->

## Enunciado resumido

Em uma grade $2 \times n$, cada célula está vazia ou tem um sapo, e toda coluna tem pelo menos um sapo. Primeiro, removemos $k$ sapos à nossa escolha. Depois, todos os que ficaram pulam ao mesmo tempo, uma vez só, para uma célula vizinha (acima, abaixo, à esquerda ou à direita), sem sair da grade. Vários sapos podem cair na mesma célula, e dois podem trocar de lugar.

Depois do salto, cada linha e cada coluna deve ter o mesmo número de sapos que tinha antes dele. Calcule o menor $k$ para o qual isso é possível.

**Limites:** até $10^4$ casos de teste; $1 \le n \le 2 \cdot 10^5$; a soma dos $n$ é no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se um sapo pula para baixo, o que outro precisa fazer para manter a contagem das linhas? E se um pula da coluna 3 para a 4?

??? dica "Dica 2"

    Os sapos se compensam em pares. O que isso diz sobre a quantidade total de sapos que ficam?

??? dica "Dica 3"

    Tente achar uma grade com número par de sapos que não funcione. Por que não aparece nenhuma?

## Solução

**Um limite inferior.** Os saltos se compensam em pares:

-   cada salto para baixo exige um salto para cima, por causa das linhas;

-   cada salto da coluna $c$ para a $c + 1$ exige um da $c + 1$ para a $c$. De fato, o total de sapos nas colunas $1$ a $c$ não muda, e só se entra nesse bloco ou se sai dele cruzando essa divisa.

Logo, o número de sapos que pulam é par. Se o total é ímpar, precisamos remover pelo menos um.

**O limite é atingido.** Vamos mostrar que, com total par, ninguém precisa sair. Chame de *cheia* a coluna com dois sapos, e de $T$ ou $B$ a coluna com um só, em cima ou embaixo. Sejam $a$ e $b$ as quantidades de $T$ e de $B$, com $a \ge b$ (o outro caso é simétrico). Como as cheias somam um número par, $a - b$ também é par.

Se todos pulassem na vertical, sobrariam $a - b$ saltos para baixo. Consertamos isso com pares de $T$ que pulam na *horizontal*, um em direção ao outro. Se há colunas cheias entre os dois, os sapos delas completam a corrente: um pula para a esquerda e o outro, para a direita.

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/cf2272/b-1.svg){ .diagrama }
</figure>

Na figura, as colunas são $T$, cheia, cheia e $T$. Entre cada par de colunas vizinhas há um salto para cada lado, e nenhum sapo muda de linha.

Falta garantir que existem $(a - b)/2$ pares desse tipo, sem repetir sapos. Ignore as cheias e olhe a sequência de $T$ e $B$. Os $T$ formam no máximo $b + 1$ grupos seguidos, pois os $B$ os separam. Um grupo de tamanho $g$ fornece $\floor{g/2} \ge (g - 1)/2$ pares. Somando, temos pelo menos

$$
\frac{a - (b + 1)}{2} = \frac{a - b}{2} - \frac{1}{2}
$$

pares. Como o número de pares é inteiro, ele é pelo menos $(a - b)/2$. Depois desses saltos, sobram $b$ colunas $T$ e $b$ colunas $B$, que pulam na vertical, assim como as cheias não usadas.

**Total ímpar.** Se $a > b$, a conta acima fornece pelo menos $(a - b - 1)/2$ pares. Fazemos exatamente essa quantidade. Sobram $b + 1$ colunas $T$ fora dos pares, removemos o sapo de uma delas e o resto se equilibra. O caso $a < b$ é simétrico, e $a = b$ não ocorre com total ímpar.

Portanto, a resposta é $0$ se o número de sapos é par e $1$ se é ímpar.

**Por que a ideia ingênua falha.** Usar só saltos verticais leva à resposta $\abs{a - b}$. No primeiro caso do exemplo oficial, ela daria $2$, mas os dois sapos podem trocar de lugar, e a resposta é $0$.

!!! exemplo "Exemplo: os casos do exemplo oficial"

    Os totais de sapos são $2$, $2$, $3$ e $1$, e as respostas são $0$, $0$, $1$ e $1$. No terceiro caso, as colunas são $T, B, T$. Removemos o primeiro sapo, e os outros dois pulam na vertical, um para cima e um para baixo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Frogs Jump"
--8<-- "editoriais/cf2272/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Achar que dois sapos não podem trocar de lugar ou dividir a mesma célula. O enunciado permite as duas coisas.

    -   Esquecer a garantia de que toda coluna tem um sapo. Sem ela, a resposta seria outra: dois sapos na mesma linha, longe um do outro, não conseguem se compensar.

    -   Confiar no padrão dos exemplos sem procurar um contraexemplo. Uma força bruta para $n$ pequeno confirma a hipótese em poucos minutos.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md), sobre invariantes e paridade.

**Testes:** o exemplo oficial e todas as grades com $n \le 5$ contra todas as escolhas de remoção e de salto. Sem envio ao juiz.
