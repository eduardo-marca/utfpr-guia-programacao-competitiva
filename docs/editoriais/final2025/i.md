---
title: "Infiltration Route"
description: "Editorial em português de Infiltration Route, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Infiltration Route

<!-- editorial:final2025/i -->

## Enunciado resumido

Um prédio tem $2N$ andares e $M$ códigos, cada um levando de um andar $S$ a um andar $T > S$. Encontre um caminho do andar $1$ ao $2N$ que não use, ao mesmo tempo, os andares $i$ e $i + N$, para nenhum $i$. **Limites:** $N \le 500$; $M \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com pares proibidos quaisquer, o problema é difícil. O que há de especial em só subir e em os pares serem $i$ e $i + N$?

??? dica "Dica 2"

    Subtraia $N$ dos andares de cima. O caminho vira dois, sobre os mesmos números. O que a restrição diz sobre eles?

??? dica "Dica 3"

    Se você sempre avança o caminho que está atrás, o que basta conferir a cada passo? O começo do segundo caminho é desconhecido: como guardar todos os possíveis de uma vez?

## Solução

**Em geral, é difícil.** Achar um caminho que evita pares proibidos é NP-difícil num grafo qualquer. A estrutura especial precisa ajudar: os andares só sobem, e os pares são $i$ e $i + N$.

**Dobre o prédio.** O caminho passa uma única vez da metade de baixo para a de cima. Subtraia $N$ dos andares de cima, e ele vira *dois* caminhos crescentes sobre os números de $1$ a $N$: um de $1$ até $a$, na metade de baixo, e outro de $b$ até $N$, na de cima, com um código de $a$ para $b + N$. A restrição diz que eles não têm número em comum.

**Avance sempre o de trás.** Guarde a posição $u$ do primeiro e $v$ do segundo. Se $u < v$, avance o primeiro; senão, o segundo. O número novo é maior que o antigo de trás, e todos os outros já visitados são menores que ele. Então basta conferir que $u \ne v$ depois do passo.

**O início desconhecido.** O segundo caminho começa em $b$, que só será conferido no fim, quando soubermos $a$. Guarde em cada estado o conjunto de inícios $b$ possíveis, num `bitset`: são $N^2$ estados e $\bigO{N M}$ transições, cada uma com $N / 64$ operações.

**O fim.** Quando o primeiro para em $a$ e o segundo já está em $w > a$, ele segue sozinho sem perigo. A resposta existe se, para algum código de $a$ para $b + N$, há um $w > a$ que alcança $N$ e que tem $b$ no conjunto do estado $(a, w)$. O caminho sai voltando pelos estados que contêm esse $b$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\frac{N^2 M}{64}}$

**Memória:** $\bigO{\frac{N^3}{64}}$

</div>

## Código

```cpp title="Infiltration Route"
--8<-- "editoriais/final2025/i.cpp"
```

**No guia:** Seções [16.4](../../16-topicos-adicionais/bitset.md) e [6.1](../../06-programacao-dinamica/fundamentos.md).
