---
title: "Inversion Insight"
description: "Editorial em português de Inversion Insight, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Inversion Insight

<!-- editorial:final2024/i -->

## Enunciado resumido

As permutações de $1$ a $N$ são ordenadas pelo número de inversões e, no empate, em ordem lexicográfica. Qual é a $K$-ésima? **Limites:** $N \le 2 \cdot 10^5$; $K \le \min(N!, 4 \cdot 10^{18})$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Conte as permutações de $m$ elementos com $k$ inversões. Quantas inversões o primeiro elemento cria?

??? dica "Dica 2"

    $K$ tem no máximo $19$ dígitos. Com $N$ grande, quantas inversões a resposta pode ter?

??? dica "Dica 3"

    A tabela completa não cabe. Primeiro descubra só o número de inversões da resposta. De quantas colunas você precisa depois disso?

## Solução

**Contar.** Seja $f(m, k)$ o número de permutações de $m$ elementos com $k$ inversões. O primeiro elemento, se é o $c$-ésimo menor contando do zero, tem $c$ menores depois dele e cria $c$ inversões:

$$
f(m, k) = \sum_{c = 0}^{m - 1} f(m - 1, k - c).
$$

A soma anda como uma janela, em $\bigO{1}$ por valor.

**O tamanho engana.** Uma tabela com todos os $k$ é impossível para $N = 2 \cdot 10^5$. Mas $K$ tem no máximo $19$ dígitos, e o número de permutações com poucas inversões cresce depressa. Para $N = 20$ são até $190$ inversões. Daí em diante o número necessário só cai: com $N = 2 \cdot 10^5$, bastam $4$. Então $200$ colunas servem sempre.

**Memória.** Duas passagens. A primeira guarda só a linha atual, com $200$ colunas, e descobre o número $k$ de inversões da resposta, descontando de $K$ os grupos anteriores. A segunda guarda todas as linhas, mas só até a coluna $k$, que é pequena quando $N$ é grande.

**Construir.** Da esquerda para a direita, tente $c = 0, 1, \ldots$ e desconte $f(m - 1, k - c)$ até o grupo que contém a resposta. Como $c \le k$, tirar o $c$-ésimo menor de uma lista guardada em ordem decrescente custa $\bigO{c}$, porque ele está perto do fim.

!!! cuidado "Cuidado"

    Limite $f$ a um valor um pouco acima de $4 \cdot 10^{18}$. Em geral, uma janela que desconta valores já limitados dá errado. Aqui não: até $20$ elementos nada passa do limite ($20! \approx 2{,}4 \cdot 10^{18}$), e daí em diante as colunas usadas estão na metade em que $f$ cresce com $k$. O que entra na janela é pelo menos o que sai, e um valor que chegou ao limite continua nele.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N k}$

**Memória:** $\bigO{N k}$

</div>

## Código

```cpp title="Inversion Insight"
--8<-- "editoriais/final2024/i.cpp"
```

**No guia:** [Seção 11.5](../../11-combinatoria-e-probabilidade/sequencias.md).
