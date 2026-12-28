---
title: "Two Santas"
description: "Editorial em português de Two Santas, do AtCoder Beginner Contest 489."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Two Santas

<!-- editorial:abc489/e -->

## Enunciado resumido

Há $M$ casas em círculo, numeradas de $1$ a $M$. Existem $N$ planos de entrega: quem segue o plano $i$ começa na casa $S_i$ e entrega presentes em $L_i$ casas seguidas, sempre andando para a direita (depois da casa $M$ vem a casa $1$). Dois Papais Noéis idênticos escolhem um plano cada um, que pode ser o mesmo. Conte as escolhas em que toda casa recebe pelo menos um presente. A ordem dos dois não importa.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $2 \le M \le 2N$; $1 \le S_i \le M$; $1 \le L_i < M$. Os planos são todos diferentes.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Os dois podem escolher o mesmo plano, ou planos com o mesmo início? Note que $L_i < M$.

??? dica "Dica 2"

    Chame de $i$ o plano que começa na casa de menor número. Estique o círculo numa reta e escreva o que $j$ precisa fazer para completar o que $i$ deixou.

??? dica "Dica 3"

    Você tem duas desigualdades por par. Em cada uma, separe o que depende só de $i$ do que depende só de $j$ e processe os planos numa ordem conveniente.

## Solução

**Do círculo para a reta.** O plano $i$ cobre as casas de $S_i$ até antes de $F_i = S_i + L_i$, em que passar de $M$ significa dar a volta. Considere um par que cobre tudo. Os inícios são diferentes: com o mesmo início, a união seria o maior dos dois planos, que não cobre $M$ casas. Seja $i$ o plano de menor início, $S_i < S_j$.

Partindo de $S_i$, uma volta completa termina em $S_i + M$. O plano $i$ cobre o começo dela, e $j$ tem de cobrir o resto:

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc489/e-1.svg){ .diagrama }
</figure>

-   não pode haver buraco entre os dois: $S_j \le F_i$;

-   $j$ precisa chegar ao fim da volta: $F_j \ge S_i + M$.

As duas condições juntas também são suficientes.

**Separar $i$ de $j$.** Reescrevemos as condições como

$$
S_i \le F_j - M \qquad\text{e}\qquad F_i \ge S_j.
$$

A ordem $S_i < S_j$ vem de graça da primeira, porque $F_j - M = S_j + L_j - M < S_j$. Logo, cada par bom é contado uma única vez, e um plano nunca forma par consigo mesmo.

**Contar.** Para cada $j$, queremos quantos planos têm $S_i$ até um limite e $F_i$ a partir de outro. Uma das condições sai pela ordem de processamento:

1.  ordene os planos por $S_i$ e as perguntas pelo limite $F_j - M$;

2.  antes de cada pergunta, insira numa árvore de Fenwick o valor $F_i$ de todos os planos com $S_i \le F_j - M$;

3.  some à resposta quantos valores inseridos são $\ge S_j$, ou seja, os inseridos menos os que são $\le S_j - 1$.

A técnica de escolher a ordem das perguntas se chama processamento *offline*.

**Por que a ideia ingênua falha.** Testar todos os pares são $2 \cdot 10^{10}$ verificações. Ordenar os planos e usar só busca binária também não basta, porque há duas condições sobre $i$ ao mesmo tempo.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $M = 10$, os planos $(S, F)$ são $(1, 5)$, $(1, 6)$, $(9, 11)$, $(6, 11)$, $(3, 8)$ e $(8, 17)$. Só três deles têm $F_j - M \ge 1$ e geram pergunta:

    | Plano $j$ | $S_i \le F_j - M$ | $F_i \ge S_j$ | $F_i$ inseridos | Contagem |
    |---|---|---|---|---|
    | $(6, 11)$ | $S_i \le 1$ | $F_i \ge 6$ | $5, 6$ | 1 |
    | $(9, 11)$ | $S_i \le 1$ | $F_i \ge 9$ | $5, 6$ | 0 |
    | $(8, 17)$ | $S_i \le 7$ | $F_i \ge 8$ | $5, 6, 8, 11$ | 2 |

    O total é $3$. No primeiro par, $(1, 6)$ com $(6, 11)$, um plano começa exatamente onde o outro termina, e isso é permitido.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N + N \log M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Two Santas"
--8<-- "editoriais/abc489/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Errar por uma casa. $F_i$ é a primeira casa *sem* presente, então $S_j = F_i$ ainda serve.

    -   Contar cada par duas vezes, uma para cada ordem. As desigualdades já fixam quem é $i$.

    -   Criar a árvore de Fenwick com tamanho $M$. Os valores $F_i$ vão até $2M - 1$.

    -   Guardar a resposta em `int`: ela chega a quase $2 \cdot 10^{10}$.

**No guia:** Seções [5.4](../../05-estruturas-de-dados/fenwick.md) e [16.2](../../16-topicos-adicionais/offline.md), sobre a árvore de Fenwick e as consultas offline.

**Testes:** os 3 exemplos oficiais, 3000 casos aleatórios com $M \le 10$ contra a marcação das casas para cada par e um caso com $N = 2 \cdot 10^5$, em que a resposta não cabe em `int`. Sem envio ao juiz.
