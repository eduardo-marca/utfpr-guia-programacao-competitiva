---
title: "Dragões em Harmonia"
description: "Editorial em português de Dragões em Harmonia, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Dragões em Harmonia

<!-- editorial:sbc2026/d -->

## Enunciado resumido

Um terreno $N \times M$ tem células livres e obstáculos. Uma folha transparente do mesmo tamanho marca as células livres. De quantas maneiras dá para pôr a folha sobre o terreno, girando-a ou virando-a, com as bordas alinhadas e todas as marcas sobre células livres? Orientações diferentes contam separadamente, mesmo que deem o mesmo desenho. **Limites:** $N, M \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    De quantas maneiras dá para girar e virar uma folha quadrada? E uma retangular?

??? dica "Dica 2"

    A folha tem tantas marcas quantas são as células livres. Se todas caem em células livres, o que se pode dizer das duas grades?

??? dica "Dica 3"

    Dá para gerar todas as orientações com uma função que gira $90$ graus e outra que espelha?

## Solução

**Quais são as orientações?** Um quadrado tem $8$: quatro rotações, com a folha de frente ou de verso. Num retângulo com $N \ne M$, as de $90$ e $270$ graus não encaixam, e sobram $4$.

**Basta comparar as grades.** A folha tem tantas marcas quantas são as células livres. Se todas caem em células livres, ocupam todas elas: a grade transformada é *igual* à original.

**Implementação.** Uma função que gira $90$ graus e o `reverse` de cada linha geram as oito orientações. Não é preciso tratar o retângulo à parte: girada de $90$ graus, a grade fica $M \times N$, e a comparação dos vetores já dá falso. Isso evita o erro mais provável, que é trocar índices em oito fórmulas escritas à mão.

**Caso de borda.** Num terreno $1 \times 1$ a resposta é $8$, e não $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{NM}$

**Memória:** $\bigO{NM}$

</div>

## Código

```cpp title="Dragões em Harmonia"
--8<-- "editoriais/sbc2026/d.cpp"
```

**No guia:** [Seção 11.6](../../11-combinatoria-e-probabilidade/burnside.md).
