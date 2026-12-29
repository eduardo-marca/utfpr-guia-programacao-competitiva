---
title: "Palíndromo"
description: "Editorial em português de Palíndromo, da primeira fase da Maratona SBC de 2015."
problema: https://judge.beecrowd.com/pt/problems/view/1941
---

# Palíndromo

<!-- editorial:problema -->

## Enunciado resumido

Dada uma palavra $S$, escolha uma **subsequência** que seja um palíndromo, isto é, apague zero ou mais letras até sobrar um palíndromo. Algumas posições de $S$ são especiais. A subsequência deve ter o **maior número possível de posições especiais** e, entre as que empatam, o **maior tamanho**. Imprima esse tamanho.

**Limites:** $S$ tem de $1$ a $2000$ letras maiúsculas, e o número de posições especiais vai de $0$ a $|S|$. Tempo de 1 segundo no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Esqueça as posições especiais. Como você acharia a maior subsequência palíndroma de um trecho $S[l..r]$?

??? dica "Dica 2"

    Olhe as duas pontas do trecho. Se as letras são iguais, as duas podem entrar. Se são diferentes, pelo menos uma sai.

??? dica "Dica 3"

    Para tratar os dois critérios de uma vez, dê um peso a cada letra. Quanto uma especial precisa valer para ganhar de qualquer quantidade de letras comuns?

## Solução

**Por que a ideia direta falha.** Existem $2^{|S|}$ subsequências. E achar primeiro o maior palíndromo, para depois contar as especiais, dá a resposta errada: o palíndromo com mais especiais pode ser menor.

**Primeiro sem especiais.** Seja $dp[l][r]$ o maior palíndromo dentro de $S[l..r]$. Olhando as pontas:

- se a letra $l$ **não** é usada, sobra $dp[l+1][r]$;
- se a letra $r$ não é usada, sobra $dp[l][r-1]$;
- se as duas são usadas, elas são o par de fora do palíndromo. Isso exige $S[l] = S[r]$ e vale $dp[l+1][r-1]$ mais as duas letras.

Não existe outro caso, então o máximo dos três é a resposta do trecho.

**Juntar os dois critérios em um número.** Queremos comparar primeiro as especiais e só depois o tamanho. Damos peso $1$ a uma letra comum e peso $10\,001$ a uma especial. A soma dos pesos de um palíndromo é

$$
10\,000 \cdot (\text{especiais}) + (\text{tamanho}).
$$

Como o tamanho nunca passa de $2000$, uma especial a mais sempre vence. A conta é a mesma de antes, somando pesos em vez de letras. No fim, o resto da divisão por $10\,000$ é o tamanho pedido.

!!! exemplo "Exemplo: o terceiro caso oficial"

    Em `ACDAAACX`, as posições especiais são $2$, $3$ e $8$, com as letras `C`, `D` e `X`.

    | Palíndromo | Posições | Especiais | Tamanho | Peso |
    |---|---|---|---|---|
    | `CAAAC` | 2, 4, 5, 6, 7 | 1 | 5 | $10\,005$ |
    | `CDC` | 2, 3, 7 | 2 | 3 | $20\,003$ |

    `CAAAC` é maior, mas `CDC` tem mais especiais e vence. A resposta é $20\,003 \bmod 10\,000 = 3$.

**Ordem de cálculo.** $dp[l][r]$ depende de trechos menores, que começam em $l + 1$ ou terminam em $r - 1$. Basta percorrer $l$ do fim para o começo e $r$ do começo para o fim.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|^2}$

**Memória:** $\bigO{|S|^2}$

</div>

## Código

```cpp title="Palíndromo"
--8<-- "editoriais/problemas/beecrowd-1941.cpp"
```

!!! cuidado "Erros comuns"

    -   Maximizar o tamanho e só depois contar as especiais.

    -   Confundir subsequência com trecho contíguo. As letras escolhidas não precisam ser vizinhas.

    -   Imprimir o número de especiais. O problema pede o tamanho.

    -   Acessar $dp[l+1][r-1]$ quando $r = l + 1$. O meio está vazio e vale $0$.

**No guia:** [Seção 6.4](../../06-programacao-dinamica/intervalos.md) (DP em intervalos).

**Testes:** os 4 casos oficiais, 300 palavras aleatórias de até 10 letras contra todas as subsequências e um caso com 2000 letras iguais, todas especiais (0,05 s). Sem envio ao juiz.
