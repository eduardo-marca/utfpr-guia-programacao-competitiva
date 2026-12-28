---
title: "Alphametic Prime"
description: "Editorial em português de Alphametic Prime, do AtCoder Beginner Contest 475."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Alphametic Prime

<!-- editorial:abc475/d -->

## Enunciado resumido

É dada uma string $S$ de letras minúsculas. Ache um número primo $P$ que, escrito em decimal sem zeros à esquerda, tenha $|S|$ algarismos e o mesmo padrão de $S$: para todo par de posições $i < j$, os algarismos $i$ e $j$ de $P$ são iguais **se e somente se** $S_i = S_j$. Imprima $-1$ se não houver nenhum. Qualquer primo válido é aceito.

**Limites:** $1 \le |S| \le 7$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Qual é o maior número que pode ser resposta? Quantos primos existem até ele?

??? dica "Dica 2"

    Dado um primo, como verificar a condição comparando pares de posições?

??? dica "Dica 3"

    Como achar todos os primos até $10^7$ de uma vez, sem testar cada número por divisões?

## Solução

**Observação 1: há poucos candidatos.** Com até $7$ algarismos, $P$ é menor que $10^7$, e só existem $664579$ primos abaixo disso. Dá para testar todos.

**Observação 2: testar é barato.** Seja $T$ o número $P$ escrito como string. São no máximo $21$ pares de posições, e para cada um conferimos se $S_i = S_j$ e $T_i = T_j$ têm a mesma resposta. Isso cobre os dois lados do “se e somente se”: letras iguais pedem algarismos iguais, e letras diferentes pedem algarismos diferentes.

**Algoritmo.** O crivo de Eratóstenes marca os compostos menores que $10^{|S|}$. Depois percorremos os números de $|S|$ algarismos, de $10^{|S| - 1}$ em diante, e paramos no primeiro primo com o padrão certo. Como começamos em uma potência de $10$, nenhum candidato tem zero à esquerda. Se o laço termina sem achar nada, testamos todos os primos possíveis, e a resposta é mesmo $-1$.

**E o caminho contrário?** Também dá para escolher um algarismo para cada letra e testar se o número é primo. Com $7$ letras diferentes, são até $9 \cdot 9 \cdot 8 \cdot 7 \cdot 6 \cdot 5 \cdot 4 = 544320$ números, o que também cabe no tempo. Percorrer os primos dispensa a recursão e o cuidado com o zero à esquerda.

!!! exemplo "Exemplo: os dois primeiros exemplos do enunciado"

    Em `motor`, só a segunda e a quarta letra são iguais.

    -   $81817$ não serve: o primeiro e o terceiro algarismo são iguais, mas `m` e `t` são letras diferentes.

    -   $10607$ serve: o $0$ se repete na segunda e na quarta posição, e os outros algarismos são todos diferentes. É o primeiro primo que o código encontra.

    Em `byebye`, o número tem a forma $\overline{xyzxyz}$, que é $1001 \cdot \overline{xyz}$. Como $1001 = 7 \cdot 11 \cdot 13$, ele nunca é primo, e a resposta é $-1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{V \log \log V + V + \pi(V) \cdot |S|^2}$

**Memória:** $\bigO{V}$

</div>

Aqui $V = 10^{|S|}$, e $\pi(V)$ é a quantidade de primos até $V$.

## Código

```cpp title="Alphametic Prime"
--8<-- "editoriais/abc475/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Conferir só um lado da condição. Letras diferentes também precisam de algarismos diferentes, e $81817$ não serve para `motor`.

    -   Aceitar um número com menos algarismos, completado com zeros. O tamanho de $P$ tem de ser exatamente $|S|$.

    -   Esquecer que $1$ não é primo. Com $|S| = 1$, o laço começa em $2$.

    -   Supor que sempre há resposta. Entre todos os padrões de até $7$ letras, $33$ não têm nenhum primo, como `aaa` e `abba`.

**No guia:** [Seção 10.4](../../10-teoria-dos-numeros/crivo.md) e [Seção 4.1](../../04-paradigmas/busca-completa.md).

**Testes:** os 3 exemplos oficiais, todos os padrões de até $6$ letras e uma amostra dos de $7$, com a existência de resposta conferida por divisões. Sem envio ao juiz.
