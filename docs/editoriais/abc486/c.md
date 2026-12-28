---
title: "Skip Lighting"
description: "Editorial em português de Skip Lighting, do AtCoder Beginner Contest 486."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Skip Lighting

<!-- editorial:abc486/c -->

## Enunciado resumido

Há $N$ lâmpadas em fila, todas apagadas, e um inteiro $K$. Em uma operação, escolhemos uma lâmpada inicial e, a partir dela, quantas quisermos andando sempre $K$ posições para a direita, sem pular nenhuma. Todas as escolhidas são acesas; acender uma lâmpada já acesa é permitido.

Dada uma string $S$ que diz quais lâmpadas devem terminar acesas (letra `o`) e quais devem terminar apagadas (ponto), calcule o menor número de operações.

**Limites:** $1 \le K < N \le 3 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma operação que começa na posição $i$ só alcança $i, i + K, i + 2K, \dots$ Separe as lâmpadas em grupos que não interferem entre si.

??? dica "Dica 2"

    Dentro de um grupo, a operação acende um trecho contínuo. Quantos trechos são necessários?

??? dica "Dica 3"

    Para contar trechos, basta contar onde cada um começa.

## Solução

As posições de uma operação têm todas o mesmo resto na divisão por $K$. Então cada classe de resto é um problema separado. Escrevendo só as lâmpadas de uma classe, em ordem, a distância $K$ vira distância $1$, e uma operação acende um **trecho contínuo** dessa fila menor.

Chamamos de *bloco* um trecho máximo de letras `o` seguidas dentro de uma classe. A resposta é o número total de blocos:

-   **é suficiente**: uma operação acende um bloco inteiro;

-   **é necessário**: nenhuma lâmpada volta a se apagar, então nenhuma operação pode tocar em uma posição que deve ficar apagada. Uma operação que acendesse lâmpadas de dois blocos passaria pela posição apagada que os separa. Logo, cada bloco precisa de uma operação só dele.

Não é preciso montar as filas menores. A lâmpada $i$ começa um bloco quando $S_i = \texttt{o}$ e a anterior da mesma classe, $i - K$, não existe ou está apagada. Contamos essas posições em uma única passada.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    $S = \texttt{ooo.oooo}$ e $K = 3$. As posições $1$ a $8$ se dividem em três filas, e os começos de bloco estão destacados:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc486/c-1.svg){ .diagrama }
    </figure>

    A primeira fila tem dois blocos, separados pela posição $4$, e as outras têm um cada. A resposta é $2 + 1 + 1 = 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Skip Lighting"
--8<-- "editoriais/abc486/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar os blocos da string original, sem separar por resto. Isso só está certo quando $K = 1$.

    -   Ler `s[i - k]` com $i < k$. As $K$ primeiras posições não têm anterior e precisam do teste `i < k` antes do acesso.

**No guia:** [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md), para estimar se uma passada cabe no tempo.

**Testes:** os 3 exemplos oficiais e todas as entradas com $N \le 9$, contra uma busca em largura pelos conjuntos de lâmpadas acesas. Sem envio ao juiz.
