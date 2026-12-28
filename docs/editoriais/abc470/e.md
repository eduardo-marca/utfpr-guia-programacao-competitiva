---
title: "Concentration"
description: "Editorial em português de Concentration, do AtCoder Beginner Contest 470."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Concentration

<!-- editorial:abc470/e -->

## Enunciado resumido

Num jogo da memória para uma pessoa, há $2N$ cartas viradas para baixo, em ordem aleatória. Cada valor $A_i$ aparece em exatamente duas delas, e os $A_i$ são distintos e conhecidos pelo jogador. Ele começa com $L$ vidas e zero ponto e repete a jogada abaixo até ficar sem vidas ou sem cartas:

-   vira uma carta e vê o valor $X$; depois, vira outra e vê o valor $Y$;

-   se $X = Y$, retira as duas e ganha $X$ pontos;

-   se $X \ne Y$, vira as duas de volta para baixo e perde uma vida.

O jogador nunca esquece uma carta que viu e joga da melhor forma possível. Calcule o valor esperado da pontuação final, com erro absoluto ou relativo de até $10^{-5}$.

**Limites:** $1 \le N, L \le 200$; $1 \le A_1 < \cdots < A_N \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se você já sabe onde estão as duas cartas de um par, retirá-las custa alguma coisa? E abrir uma carta nunca vista, ensina algo?

??? dica "Dica 2"

    Com a estratégia decidida, ela depende dos valores escritos nas cartas? O que isso diz sobre a chance de cada par ser retirado?

??? dica "Dica 3"

    Descreva o jogo com três números: pares em que nenhuma carta foi vista, pares com uma carta vista e vidas.

## Solução

**Passo 1: a melhor estratégia.** Chamamos de *oculta* uma carta que nunca foi vista.

-   Um par com as duas posições conhecidas deve ser retirado logo. Não custa vida, e adiar só traz o risco de o jogo acabar antes.

-   Se não há par pronto, a primeira carta deve ser oculta. Quem abre antes uma carta conhecida $v$ e depois uma oculta só acerta se a oculta for a companheira de $v$. Abrindo a oculta primeiro, esse acerto continua possível, e ainda podemos escolher a segunda carta sabendo o que saiu.

-   Se a primeira carta é a companheira de uma conhecida, retiramos o par.

-   Se ela é de um valor novo, a segunda também deve ser oculta. Abrir uma conhecida é erro certo, enquanto a oculta pode acertar e, se errar, ao menos mostra mais uma carta.

**Passo 2: os valores não importam.** Nenhuma das decisões acima olha para o que está escrito nas cartas, e o embaralhamento trata todos os pares do mesmo jeito. Logo, todo par tem a mesma probabilidade de ser retirado. Pela linearidade da esperança,

$$
\text{resposta} = \frac{A_1 + \cdots + A_N}{N} \cdot
(\text{número esperado de pares retirados}).
$$

**Passo 3: a DP.** Seja $f_v(k, m)$ o número esperado de pares que ainda serão retirados com $v$ vidas, $k$ pares em que nenhuma carta foi vista e $m$ pares em que exatamente uma foi vista. As cartas ocultas são $u = 2k + m$, e qualquer uma pode sair com a mesma chance.

*Primeira carta:*

-   com probabilidade $\frac{m}{u}$, é a companheira de uma conhecida. O par sai: $1 + f_v(k, m - 1)$;

-   com probabilidade $\frac{2k}{u}$, é de um par novo, e abrimos uma segunda carta entre as $u - 1$ ocultas que restam.

*Segunda carta, depois de uma nova:*

| O que sai | Probabilidade | Valor |
|---|---|---|
| a companheira da primeira | $\frac{1}{u - 1}$ | $1 + f_v(k - 1, m)$ |
| a companheira de outra conhecida | $\frac{m}{u - 1}$ | $1 + f_{v-1}(k - 1, m)$, ou $0$ se $v = 1$ |
| uma carta de outro par novo | $\frac{2(k - 1)}{u - 1}$ | $f_{v-1}(k - 2, m + 2)$ |

Na segunda linha da tabela, a jogada é um erro e custa uma vida, mas agora conhecemos um par completo. Se ainda há vida, ele sai de graça na jogada seguinte, e por isso aparece o $1 +$. A quantidade $m$ não muda: um par deixou de ter só uma carta vista, e o da primeira carta passou a ter.

Com $0$ vidas, $f_0 = 0$. O número pedido no passo 2 é $f_L(N, 0)$.

**Por que a ideia ingênua falha.** Guardar no estado a situação de cada valor (nenhuma carta vista, uma, duas ou par já retirado) leva a $4^N$ situações. A simetria do passo 2 é o que permite guardar só as quantidades.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    São $N = 3$ pares e $L = 2$ vidas. No começo, a primeira carta é sempre nova, e restam $5$ ocultas:

    $$
    f_2(3, 0) = \tfrac15 \bigl(1 + f_2(2, 0)\bigr) + \tfrac45 f_1(1, 2).
    $$

    -   $f_2(2, 0) = 2$: com dois pares e duas vidas, o único erro possível já revela tudo.

    -   $f_1(1, 2)$: há $4$ ocultas. Com chance $\frac24$, sai a companheira de uma conhecida, e o valor é $1 + f_1(1, 1) = 1 + \frac43$. Com chance $\frac24$, sai uma nova. Nesse caso, a segunda acerta com chance $\frac13$ e então os $3$ pares saem; senão, o jogo acaba. O total é $\frac12 \cdot \frac73 + \frac12 \cdot \frac13 \cdot 3 = \frac53$.

    Então, $f_2(3, 0) = \frac15 \cdot 3 + \frac45 \cdot \frac53 = \frac{29}{15}$. A média dos valores é $2$, e a resposta é $\frac{58}{15} = 3{,}8666\ldots$

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 L}$

**Memória:** $\bigO{N^2}$

</div>

São cerca de $4 \cdot 10^6$ estados, porque $k + m \le N$. A memória é $\bigO{N^2}$ porque cada camada só usa a anterior.

## Código

```cpp title="Concentration"
--8<-- "editoriais/abc470/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar o par revelado por um erro quando era a última vida. O jogo termina antes de ele ser retirado. É o teste `v > 1` do código.

    -   Usar $2k$ no lugar de $2(k - 1)$ na última linha da tabela. A primeira carta já ocupou um dos pares novos.

    -   Fazer as contas de probabilidade com inteiros: `m / ocultas` seria sempre $0$ ou $1$. No código, `ocultas` é `double`.

    -   Imprimir com a precisão padrão do `cout`, de $6$ algarismos significativos. Use `setprecision`.

**No guia:** [Seção 6.8](../../06-programacao-dinamica/probabilidade.md) e [Seção 11.7](../../11-combinatoria-e-probabilidade/probabilidade.md), que trata da linearidade da esperança.

**Testes:** os 3 exemplos oficiais, 100 casos com $N, L \le 5$ contra uma busca que experimenta todas as jogadas possíveis, inclusive as que o passo 1 descarta, e um caso com $N = L = 200$. Sem envio ao juiz.
