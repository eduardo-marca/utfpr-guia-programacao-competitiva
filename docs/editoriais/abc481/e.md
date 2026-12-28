---
title: "Most Brilliant Starry Sky"
description: "Editorial em português de Most Brilliant Starry Sky, do AtCoder Beginner Contest 481."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Most Brilliant Starry Sky

<!-- editorial:abc481/e -->

## Enunciado resumido

Há $N$ estrelas no plano, a $i$-ésima em $(X_i, Y_i)$. Trace uma reta que passe pela origem e não passe por nenhuma estrela, e escolha um dos dois lados dela. Qual é o maior número de estrelas que o lado escolhido pode ter? Responda a $T$ casos de teste.

**Limites:** $1 \le T \le 2 \cdot 10^5$; $1 \le N \le 2 \cdot 10^5$, com soma dos $N$ de no máximo $2 \cdot 10^5$; $\abs{X_i}, \abs{Y_i} \le 10^9$. Nenhuma estrela está na origem, e nenhuma reta pela origem contém duas estrelas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Gire a reta em torno da origem. Em que momentos a contagem de um lado muda? E de quanto ela muda?

??? dica "Dica 2"

    Depois de meia-volta, a reta é a mesma, com os lados trocados. Então basta girar $180^\circ$.

??? dica "Dica 3"

    A reta encontra uma estrela em $P$ no mesmo momento em que encontraria outra em $-P$. Use isso para ordenar todas num intervalo de $180^\circ$.

## Solução

Há infinitas retas, mas a contagem só muda quando a reta passa por uma estrela. Entre duas passagens, todas as retas são equivalentes.

**Girar a reta.** Comece com a reta quase em cima do eixo $x$, girada um pouquinho no sentido *horário*, e escolha o lado de cima. Ele contém as estrelas com $y > 0$ e também as com $y = 0$ e $x > 0$, isto é, as de ângulo em $[0^\circ, 180^\circ)$. Agora gire a reta $180^\circ$ no sentido anti-horário, com o lado escolhido girando junto.

Cada estrela é encontrada exatamente uma vez nesse giro:

-   se ela começou dentro do lado escolhido, passa para fora, e a contagem diminui $1$;

-   se começou fora, passa para dentro, e a contagem aumenta $1$.

Como nenhuma reta pela origem tem duas estrelas, elas são encontradas uma de cada vez. A cada momento, um lado tem `agora` estrelas e o outro tem $N -$`agora`. A resposta é o maior valor visto entre os dois.

**Em que ordem?** Uma estrela de ângulo em $[0^\circ, 180^\circ)$ é encontrada quando a reta chega ao ângulo dela. Uma de ângulo $\theta$ maior é encontrada pela outra metade da reta, no ângulo $\theta - 180^\circ$. Por isso trocamos $(x, y)$ por $(-x, -y)$ nas estrelas que começam fora, e ordenamos todas pelo ângulo.

**Ordenar sem números reais.** Com todos os ângulos em $[0^\circ, 180^\circ)$, o ponto $a$ vem antes de $b$ exatamente quando o produto vetorial é positivo:

$$
x_a\, y_b - y_a\, x_b > 0.
$$

Cada produto chega a $10^{18}$ e a diferença, a $2 \cdot 10^{18}$, o que cabe em `long long`.

**Por que as ideias ingênuas falham.** Testar uma reta por estrela e contar os lados do zero custa $N^2 = 4 \cdot 10^{10}$ operações. Ordenar com `atan2` é arriscado: com coordenadas até $10^9$, dois ângulos podem diferir em cerca de $10^{-18}$, menos do que a precisão de um `double`.

!!! exemplo "Exemplo: primeiro caso do enunciado"

    As estrelas são $(2, 1)$, $(2, -1)$, $(-1, 2)$ e $(-2, -3)$. No desenho, as cheias começam dentro do lado escolhido e as vazias, fora. Os quadrados são as posições refletidas das estrelas vazias.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc481/e-1.svg){ .diagrama }
    </figure>

    O lado escolhido começa com $2$ estrelas. Girando:

    | Posição na ordem | Estrela | Lado escolhido | Outro lado |
    |---|---|---|---|
    | (início) |  | 2 | 2 |
    | $(2, 1)$ | $(2, 1)$ sai | 1 | **3** |
    | $(2, 3)$ | $(-2, -3)$ entra | 2 | 2 |
    | $(-1, 2)$ | $(-1, 2)$ sai | 1 | **3** |
    | $(-2, 1)$ | $(2, -1)$ entra | 2 | 2 |

    O maior valor é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

O tempo vale para a soma dos $N$ de todos os casos.

## Código

```cpp title="Most Brilliant Starry Sky"
--8<-- "editoriais/abc481/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar o produto vetorial para ordenar as estrelas sem refletir. Num círculo inteiro, ele não define uma ordem: $a$ pode vir antes de $b$, $b$ antes de $c$ e $c$ antes de $a$.

    -   Olhar só para o lado escolhido e esquecer $N -$`agora`.

    -   Tratar mal as estrelas no eixo $x$. A de ângulo $0^\circ$ começa dentro, e a de $180^\circ$ começa fora e é refletida.

    -   Multiplicar as coordenadas em `int`.

**No guia:** [Seção 15.11](../../15-geometria/varredura.md), que inclui a ordenação angular, e [Seção 15.2](../../15-geometria/vetores.md), sobre o produto vetorial.

**Testes:** o exemplo oficial, 3000 casos aleatórios com $N \le 9$ contra todas as retas de direção inteira pequena e um caso com $N = 2 \cdot 10^5$ e ângulos muito próximos. Sem envio ao juiz.
