---
title: "Digit Sum"
description: "Editorial em português de Digit Sum, do AtCoder Educational DP Contest, problema S."
problema: https://atcoder.jp/contests/dp/tasks/dp_s
---

# Digit Sum

<!-- editorial:problema -->

## Enunciado resumido

Quantos inteiros de 1 a $K$ têm a soma dos dígitos múltipla de $D$? Responda com o resto da divisão por $10^9 + 7$.

**Limites:** $1 \le K < 10^{10000}$ e $1 \le D \le 100$. O número $K$ pode ter 10000 dígitos. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    $K$ não cabe em nenhum tipo inteiro. Leia-o como texto e construa os números dígito a dígito.

??? dica "Dica 2"

    O que precisa ser lembrado sobre os dígitos já escolhidos? A soma exata é necessária?

??? dica "Dica 3"

    Quando o próximo dígito pode ser qualquer um de 0 a 9, e quando ele é limitado pelo dígito de $K$?

## Solução

**Por que testar cada número falha.** São até $10^{10000}$ números.

**Montar da esquerda para a direita.** Escolha os dígitos de um número com o mesmo comprimento de $K$ (zeros à esquerda representam os menores). Duas informações bastam:

- a soma dos dígitos até aqui, só o **resto por $D$**;
- se o prefixo ainda é **igual** ao de $K$ ou já é **menor**.

Se já é menor, o próximo dígito pode ser qualquer um. Se ainda é igual, o dígito vai no máximo até o de $K$: menor que ele, o número passa a ser menor; igual, continua igual.

**Só um prefixo é igual.** Então o estado "igual" não precisa de tabela: basta uma variável com o resto da soma dos dígitos de $K$. A tabela $livre[r]$ conta os prefixos já menores com resto $r$.

!!! exemplo "Exemplo: $K = 30$ e $D = 4$"

    | Depois de ler | $livre[0]$ | $livre[1]$ | $livre[2]$ | $livre[3]$ | Resto do prefixo de $K$ |
    |---|---:|---:|---:|---:|---:|
    | nada | 0 | 0 | 0 | 0 | 0 |
    | `3` | 1 | 1 | 1 | 0 | 3 |

    Depois do primeiro dígito, os menores que 3 são 0, 1 e 2. O segundo dígito de $K$ é 0, então o prefixo igual não gera novos menores. Queremos o resto final 0: do resto 0, servem os dígitos 0, 4 e 8. Do 1, servem 3 e 7. Do 2, servem 2 e 6. São 7: os números 0, 4, 8, 13, 17, 22 e 26. Tirando o zero, 6.

**Os ajustes finais.** O próprio $K$ entra na conta se a soma dele é múltipla de $D$. O número 0 foi contado e precisa sair, porque o intervalo começa em 1.

<div class="complexidade" markdown>

**Tempo:** $\bigO{10 \cdot L \cdot D}$

**Memória:** $\bigO{L + D}$

</div>

$L$ é a quantidade de dígitos de $K$. São $10^7$ passos.

## Código

```cpp title="Digit Sum"
--8<-- "editoriais/problemas/dp-s.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de tirar o zero, ou subtrair 1 sem somar o módulo: o resultado pode ficar negativo.

    -   Esquecer de contar o próprio $K$.

    -   Usar recursão com 10000 níveis e uma tabela com a soma exata, sem necessidade.

**No guia:** [Seção 6.6](../../06-programacao-dinamica/digitos.md#números-enormes-a-versão-iterativa) (DP em dígitos, versão iterativa).

**Testes:** os 3 casos oficiais, 900 casos aleatórios com $K \le 3000$ contra a contagem direta e casos com 10000 dígitos, um deles com resposta conhecida (0,03 s). Sem envio ao juiz.
