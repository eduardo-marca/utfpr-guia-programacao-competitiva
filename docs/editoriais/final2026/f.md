---
title: "Father's Footsteps"
description: "Editorial em português de Father's Footsteps, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Father's Footsteps

<!-- editorial:final2026/f -->

## Enunciado resumido

Dada uma sequência de $N$ valores, escolha um valor e apague todas as suas ocorrências, de modo a minimizar o número de vizinhos diferentes no que sobra. **Limite:** $N \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Valores iguais seguidos não mudam a conta. O que sobra depois de juntá-los?

??? dica "Dica 2"

    Ao apagar um bloco no meio, quantas trocas somem, e quando aparece uma nova? Os blocos do mesmo valor atrapalham uns aos outros?

## Solução

Junte primeiro os valores iguais seguidos, o que não muda a resposta. Agora são $M$ blocos e $M - 1$ trocas, e dois blocos do mesmo valor nunca são vizinhos. Por isso cada bloco apagado pode ser analisado sozinho:

-   na ponta, some uma troca;

-   no meio, somem duas e, se os dois vizinhos são diferentes, aparece uma entre eles.

Some o ganho por valor e fique com o maior. Em $1\,2\,1\,2\,3\,2\,1$ (o primeiro exemplo, já com os blocos juntos), o valor $1$ ganha $1 + 2 + 1 = 4$ das $6$ trocas, e sobram $2$.

!!! cuidado "Cuidado"

    Não basta apagar o valor mais frequente: em $1\,1\,1\,2\,3\,2$, apagar o $1$ deixa duas trocas, e apagar o $2$ deixa uma.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Father's Footsteps"
--8<-- "editoriais/final2026/f.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).
