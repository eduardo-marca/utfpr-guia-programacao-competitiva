---
title: "Rectangle Filling"
description: "Editorial em português de Rectangle Filling, do AtCoder Beginner Contest 475."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Rectangle Filling

<!-- editorial:abc475/f -->

## Enunciado resumido

É dada uma grade com $H$ linhas e $W$ colunas, com casas brancas (`.`) e pretas (`#`). Você pode fazer, no máximo uma vez, a operação de escolher um retângulo e pintar de preto todas as casas dele. Quantas grades diferentes podem ser obtidas?

**Limites:** $H, W \ge 1$; $H \cdot W \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quando dois retângulos diferentes levam à mesma grade? Entre todos os que dão o mesmo resultado, qual você escolheria para representá-lo?

??? dica "Dica 2"

    O representante é o menor retângulo que contém as casas pintadas. O que precisa haver em cada um dos quatro lados dele?

??? dica "Dica 3"

    Como $H \cdot W \le 2 \cdot 10^5$, o menor dos dois lados é no máximo $447$. Fixe a linha de cima e a de baixo e percorra as colunas.

## Solução

**Passo 1: um representante para cada resultado.** O resultado depende só de *quais casas brancas* foram pintadas. Se nenhuma foi, a grade não muda, e isso conta como $1$ resultado. Senão, considere o menor retângulo que contém as casas brancas pintadas. Ele fica dentro do retângulo escolhido, e por isso pinta as mesmas casas brancas:

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc475/f-1.svg){ .diagrama }
</figure>

Um retângulo é o menor possível exatamente quando nenhum lado pode ser encolhido, isto é, quando a primeira linha, a última linha, a primeira coluna e a última coluna dele têm, cada uma, pelo menos uma casa branca. Dois desses retângulos nunca dão o mesmo resultado, porque as casas brancas pintadas determinam o menor retângulo. A resposta é $1$ mais a quantidade deles.

**Passo 2: fixar as linhas.** Se $H > W$, transpomos a grade, o que não muda a resposta. Agora $H \le \sqrt{2 \cdot 10^5} < 448$. Fixe a linha de cima $a$ e a de baixo $b$. Falta contar os pares de colunas $\mathit{esq} \le \mathit{dir}$ tais que:

1.  as colunas $\mathit{esq}$ e $\mathit{dir}$ têm alguma casa branca entre as linhas $a$ e $b$; chamamos essas colunas de *boas*;

2.  a linha $a$ tem uma casa branca entre $\mathit{esq}$ e $\mathit{dir}$;

3.  a linha $b$ também.

**Passo 3: percorrer a coluna direita.** Para uma coluna $\mathit{dir}$ boa, seja $u_a$ a última coluna até $\mathit{dir}$ com casa branca na linha $a$, e $u_b$ a mesma coisa para a linha $b$. As condições 2 e 3 valem se e só se $\mathit{esq} \le \min(u_a, u_b)$. Então $\mathit{dir}$ contribui com o número de colunas boas até $\min(u_a, u_b)$.

Mantemos a contagem de colunas boas durante a varredura. Sempre que a linha $a$ tem uma casa branca na coluna atual, guardamos a contagem em $\mathit{lim}_a$; idem para $b$ e $\mathit{lim}_b$. Como a contagem nunca diminui, a contribuição é $\min(\mathit{lim}_a, \mathit{lim}_b)$, em tempo constante.

Quando $b$ aumenta em um, uma coluna passa a ser boa se tem casa branca na linha nova. Basta atualizar um vetor.

**Custo.** São cerca de $H^2/2$ pares de linhas e $W$ colunas: $\frac{H}{2} \cdot (HW) \le \frac{447}{2} \cdot 2 \cdot 10^5 \approx 4{,}5 \cdot 10^7$ passos.

**Por que a ideia ingênua falha.** Contar todos os retângulos conta o mesmo resultado várias vezes. E, mesmo com um teste em tempo constante para cada um, há cerca de $H^2 W^2 / 4 = 10^{10}$ retângulos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    A grade é `#..` sobre `.##`. Com $a = 1$ e $b = 2$, todas as colunas são boas:

    | $\mathit{dir}$ | 1 | 2 | 3 |
    |---|---|---|---|
    | colunas boas até aqui | 1 | 2 | 3 |
    | $\mathit{lim}_a$ (linha `#..`) | 0 | 2 | 3 |
    | $\mathit{lim}_b$ (linha `.##`) | 1 | 1 | 1 |
    | contribuição | 0 | 1 | 1 |

    São $2$ retângulos. Só com a linha $1$, as colunas boas são $2$ e $3$, e as contribuições são $1 + 2 = 3$. Só com a linha $2$, há $1$. O total é $1 + 2 + 3 + 1 = 7$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{HW \min(H, W)}$

**Memória:** $\bigO{HW}$

</div>

## Código

```cpp title="Rectangle Filling"
--8<-- "editoriais/abc475/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer a grade original. Ela sempre pode ser obtida, e conta uma única vez, mesmo quando muitos retângulos não mudam nada.

    -   Fixar os pares do lado *maior*. Com $H = 2 \cdot 10^5$ e $W = 1$, seriam $2 \cdot 10^{10}$ pares.

    -   Usar `int` na resposta. Uma grade branca de $447 \times 447$ dá $10025616385$.

    -   Exigir casas brancas nos quatro *cantos*. Basta uma em cada lado, em qualquer posição, e a mesma casa pode servir a dois lados.

**No guia:** [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md), sobre contar cada objeto uma única vez, e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md), para as contagens acumuladas.

**Testes:** os 3 exemplos oficiais, todas as grades com até $12$ casas e 1500 grades aleatórias de até $7 \times 7$, contra o conjunto dos resultados de todos os retângulos. Também 4 grades brancas com $H \cdot W$ perto do máximo, em que a resposta tem fórmula. Sem envio ao juiz.
