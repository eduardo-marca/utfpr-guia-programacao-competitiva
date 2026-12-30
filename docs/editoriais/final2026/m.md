---
title: "Moving Mountains"
description: "Editorial em português de Moving Mountains, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Moving Mountains

<!-- editorial:final2026/m -->

## Enunciado resumido

Dois perfis de montanha são sequências balanceadas de `U` e `D`, de mesmo tamanho. Uma operação troca um trecho $\texttt{D}\texttt{U}^k\texttt{D}$ por $\texttt{U}^k\texttt{D}\texttt{D}$ em um deles. Ache o menor número de operações para os dois ficarem iguais. **Limite:** tamanho até $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Descreva cada perfil por outra sequência: quantos `U` há antes de cada `D`. O que a operação faz com ela?

??? dica "Dica 2"

    Escolha as alturas do perfil final. Quanto custa levar o começo de cada bloco até o lugar dele?

??? dica "Dica 3"

    Onde começa o bloco seguinte ao de uma altura $v$? Isso depende de qual é a altura seguinte? Se não depende, as escolhas são independentes.

## Solução

**Reformule.** Seja $n$ o número de `D` e $a_i$ quantos `U` há antes do $i$-ésimo `D`. A sequência $a$ é não decrescente e termina em $n$. A operação faz $a_i \gets a_{i+1}$ quando $a_i < a_{i+1}$. O outro perfil dá uma sequência $b$.

**Quanto custa um destino.** Os valores só andam para a esquerda, um passo por operação. Se o perfil final $c$ usa a altura $v$, ela tem de existir em $a$ e em $b$. Levar o começo do bloco de $v$ da posição $\mathrm{ini}_a(v)$ até a posição $p$ custa $\mathrm{ini}_a(v) - p$. O total é a soma, sobre as alturas usadas, de

$$
\mathrm{ini}_a(v) + \mathrm{ini}_b(v) - 2 p(v) .
$$

**Onde cada bloco começa.** Queremos os $p$ o mais à direita possível. O primeiro bloco começa na posição $1$. Depois de $v$, o bloco seguinte precisa começar assim que $a$ ou $b$ passa de $v$, porque alturas não diminuem. Essa posição, $g(v)$, é o menor dos fins dos blocos de $v$ mais um, e **não depende** de qual é a altura seguinte.

**Escolhas independentes.** Passe o termo $-2g(v)$ do bloco seguinte para o próprio $v$. Cada altura comum $v < n$ contribui com $\mathrm{ini}_a(v) + \mathrm{ini}_b(v) - 2g(v)$, sem depender das outras: escolha as que dão valor negativo. A altura $n$ entra sempre.

**Exemplo.** No primeiro exemplo, $a = (2, 2, 3)$ e $b = (3, 3, 3)$. A única altura comum é $3$, com começos $3$ e $1$, e o custo é $3 + 1 - 2 \cdot 1 = 2$.

!!! nota "Observação"

    Só duas equipes resolveram este problema durante a prova, e a solução tem poucas linhas. O difícil é achar a representação. O teste confere a fórmula com uma BFS nos perfis, para todos os pares com até $12$ letras.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Moving Mountains"
--8<-- "editoriais/final2026/m.cpp"
```

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md).
