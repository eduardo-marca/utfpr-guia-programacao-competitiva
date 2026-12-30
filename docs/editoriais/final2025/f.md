---
title: "Fuzzy Factorization"
description: "Editorial em português de Fuzzy Factorization, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Fuzzy Factorization

<!-- editorial:final2025/f -->

## Enunciado resumido

Dado $X \le 10^{1000}$, imprima a fatoração em primos de algum $Y$ com $|X - Y| \le 10^{-9} X$ e com todos os primos até $10^{18}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Você não precisa fatorar $X$, só um número próximo. Que números enormes são fáceis de fatorar?

??? dica "Dica 2"

    Se você escrever $Y = a \cdot 2^e$, com $a$ sendo a parte inteira de $X / 2^e$, qual é o erro relativo? De que tamanho $a$ precisa ser?

## Solução

**Escolha um $Y$ fácil.** Fatorar $X$ é impossível, mas um número da forma $a \cdot 2^e$ se fatora assim que $a$ é pequeno. Tome $a = \floor{X / 2^e}$. O que se perde é menos que $2^e$, e o erro relativo é menor que $\frac{2^e}{a \cdot 2^e} = \frac{1}{a}$.

**O tamanho exato.** Basta $a \ge 10^9$. Divida $X$ por $2$ até ficar abaixo de $2^{31}$: se houve alguma divisão, $a \ge 2^{30} > 10^9$. Se não houve, $Y = X$. E um número menor que $2^{31}$ se fatora por tentativa, com divisores até $46\,340$. Não é preciso o algoritmo de Pollard, que o limite de $10^{18}$ sugere.

**Número grande.** Guarde $X$ em base $10^9$. A única operação é dividir por $2$, do bloco mais alto para o mais baixo, levando o resto. São cerca de $3300$ divisões de $112$ blocos.

!!! cuidado "Cuidado"

    O fator $2$ pode vir do $e$ e também do $a$: some os dois expoentes, para não imprimir o mesmo primo duas vezes.

<div class="complexidade" markdown>

**Tempo:** $\bigO{D^2 + \sqrt{2^{31}}}$

**Memória:** $\bigO{D}$

</div>

## Código

```cpp title="Fuzzy Factorization"
--8<-- "editoriais/final2025/f.cpp"
```

**No guia:** [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md).
