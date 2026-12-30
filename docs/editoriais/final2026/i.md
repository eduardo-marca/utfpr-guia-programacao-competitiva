---
title: "Imprecise Location"
description: "Editorial em português de Imprecise Location, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Imprecise Location

<!-- editorial:final2026/i -->

## Enunciado resumido

São $N$ retângulos com lados paralelos aos eixos, sem bordas em comum: dois deles são disjuntos, ou um está dentro do outro. Para cada um dos $Q$ quadrados de centro $(X, Y)$ e raio $R$, ache o menor retângulo que o contém. Nenhum canto de quadrado está em uma borda. **Limites:** $N, Q \le 2 \cdot 10^5$ e coordenadas até $10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quais pontos do quadrado bastam para saber se um retângulo o contém?

??? dica "Dica 2"

    Os retângulos formam uma árvore por inclusão. Se você sabe o menor retângulo de cada um de dois pontos, qual é o menor que contém os dois?

??? dica "Dica 3"

    Para achar o menor retângulo de um ponto, varra em $x$ com os lados horizontais ordenados por $y$. O que o lado logo abaixo do ponto informa?

## Solução

**De quadrados a pontos.** Um retângulo contém o quadrado se, e somente se, contém dois cantos opostos dele. Os retângulos formam uma árvore por inclusão, e os que contêm um ponto são os ancestrais do menor deles. A resposta é o **LCA** dos menores retângulos dos dois cantos. O plano inteiro entra como raiz, e chegar a ela significa `*`.

**O menor retângulo de um ponto.** Varra em $x$ e guarde, ordenados por $y$, os lados horizontais dos retângulos ativos. Para cada lado, anote a região que fica logo *acima* dele: no lado de baixo, o próprio retângulo; no de cima, o pai. O lado imediatamente abaixo do ponto dá a resposta.

**A árvore sai de graça.** O pai de um retângulo é a resposta para o seu canto inferior esquerdo, no momento em que ele entra na varredura.

!!! cuidado "Cuidado"

    Em um mesmo $x$, um retângulo pode sair e outro entrar na mesma faixa de $y$: tire antes de pôr. E os cantos dos quadrados vão até $2 \cdot 10^9$, que não cabe em `int`.

**Uma tentativa que falha.** Achar o menor retângulo do centro e subir de pai em pai até caber o quadrado é correto, mas lento: com $N$ retângulos encaixados, cada consulta pode subir $N$ níveis. Trocar a subida por *binary lifting* também resolve.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{(N + Q) + N \log N}$

</div>

## Código

```cpp title="Imprecise Location"
--8<-- "editoriais/final2026/i.cpp"
```

**No guia:** [Seção 15.11](../../15-geometria/varredura.md).
