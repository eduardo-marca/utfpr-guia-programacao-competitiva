---
title: "Latam++"
description: "Editorial em português de Latam++, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Latam++

<!-- editorial:final2023/l -->

## Enunciado resumido

Uma expressão é um nome (letras minúsculas), uma expressão entre parênteses, ou duas expressões ligadas por `+`, `-`, `*` ou `/`. Conte os trechos de $S$ que são expressões válidas. **Limite:** $\abs{S} \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A gramática é ambígua. Encontre um jeito único de escrever cada expressão, como uma sequência de termos e operadores.

??? dica "Dica 2"

    Seja $f_i$ o número de expressões que começam em $i$. Se depois do primeiro termo há um operador, como $f_i$ depende de um $f$ mais à direita?

??? dica "Dica 3"

    Para saber se o trecho entre dois parênteses é válido, basta olhar pares de caracteres vizinhos. Quais são proibidos?

## Solução

**Forma única.** A gramática é ambígua, mas toda expressão se escreve de um só jeito como termos ligados por operadores, em que um termo é um nome ou um par de parênteses com uma expressão dentro.

**DP.** Seja $f_i$ o número de expressões que começam em $i$. Vá da direita para a esquerda:

-   se $S_i$ é letra, o nome pode parar em qualquer ponto da sequência de letras que começa em $i$: são tantas expressões quantas letras;

-   se $S_i$ é `(` e o trecho até o par dele é válido, há uma expressão, o termo inteiro;

-   nos dois casos, se depois do termo *inteiro* vem um operador, na posição $j$, some $f_{j+1}$.

A resposta é a soma dos $f_i$.

**O trecho entre parênteses é válido?** Como os parênteses casam, basta que cada par de vizinhos seja permitido: por exemplo, não pode haver `()`, nem `)(`, nem operador logo depois de `(`. Conte os vizinhos proibidos com somas de prefixos e a pergunta sai em $\bigO{1}$.

!!! cuidado "Cuidado"

    Um nome cortado antes do fim não pode ser seguido de operador: a próxima posição é uma letra. Por isso o termo $f_{j+1}$ entra uma vez só.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="Latam++"
--8<-- "editoriais/final2023/l.cpp"
```

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md).
