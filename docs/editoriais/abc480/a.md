---
title: "ADjacent"
description: "Editorial em português de ADjacent, do AtCoder Beginner Contest 480."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# ADjacent

<!-- editorial:abc480/a -->

## Enunciado resumido

Uma grade $2 \times 2$ contém as letras `A`, `B`, `C` e `D`, uma em cada casa. Responda `Yes` se as casas de `A` e `D` têm um lado em comum e `No` caso contrário.

**Limites:** as quatro letras são distintas. A entrada traz as duas linhas da grade, com as letras sem espaço entre elas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Em uma grade $2 \times 2$, quais pares de casas *não* são vizinhos?

??? dica "Dica 2"

    Junte as duas linhas em uma string de $4$ letras. Em que posições ficam as casas de cada diagonal?

## Solução

Há seis pares de casas, e só dois deles não têm lado em comum: as duas diagonais. É mais fácil reconhecer a diagonal do que listar os quatro casos em que a resposta é `Yes`.

Juntando as linhas em uma string $s$, as posições ficam assim:

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc480/a-1.svg){ .diagrama }
</figure>

As diagonais são $\{0, 3\}$ e $\{1, 2\}$. Nos dois casos a soma das posições é $3$, e nenhum outro par soma $3$: os que restam somam $1$, $2$, $4$ e $5$. Então a resposta é `No` exatamente quando as posições de `A` e de `D` somam $3$.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    Com `AB` em cima e `CD` embaixo, temos $s =$`ABCD`. A letra `A` está na posição $0$ e `D`, na posição $3$. A soma é $3$, e a resposta é `No`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="ADjacent"
--8<-- "editoriais/abc480/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Procurar `AD` como trecho da string. Isso ignora `DA` e os pares na vertical, e ainda aceita as posições $1$ e $2$, que são uma diagonal.

    -   Ler quatro strings separadas. As letras de uma linha vêm juntas.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura do enunciado.

**Testes:** os 3 exemplos oficiais e as $24$ grades possíveis contra a distância entre as casas. Sem envio ao juiz.
