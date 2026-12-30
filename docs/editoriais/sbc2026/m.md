---
title: "Micro-ondas"
description: "Editorial em português de Micro-ondas, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Micro-ondas

<!-- editorial:sbc2026/m -->

## Enunciado resumido

Um grafo tem $N$ pontos e $M$ ligações bidirecionais. Cada ligação tem uma latência $f$ pela fibra e, às vezes, outra $w$ por micro-ondas ($w = -1$ se não houver). Usando no máximo $K$ ligações de micro-ondas, qual é a menor latência entre os pontos $1$ e $N$? Sempre existe caminho só com fibra. **Limites:** $N \le 10^5$; $M \le 2 \cdot 10^5$; $K \le 10$; $f, w \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Por que não basta guardar a menor distância até cada ponto? O que uma chegada mais tardia pode ter de melhor?

??? dica "Dica 2"

    Que informação, com só $11$ valores possíveis, falta no estado do Dijkstra?

## Solução

**O que o Dijkstra comum esquece.** Guardar só a menor distância até cada ponto não basta: chegar um pouco mais tarde, mas com um micro-ondas a mais para usar, pode ser melhor.

**Grafo em camadas.** Ponha no estado o que falta: (ponto, quantos micro-ondas já usados). São $11$ cópias do grafo. A fibra liga pontos da mesma camada, e o micro-ondas leva à camada seguinte. São até $1{,}1$ milhão de estados e cerca de $8$ milhões de transições. A resposta é o menor valor de $N$ entre todas as camadas, já que não é preciso gastar os $K$.

**Detalhes.** O micro-ondas pode ser pior que a fibra, e nada precisa ser feito quanto a isso: as duas opções são testadas. As distâncias passam de $2^{31}$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{K (N + M) \log (KN)}$

**Memória:** $\bigO{K N + M}$

</div>

## Código

```cpp title="Micro-ondas"
--8<-- "editoriais/sbc2026/m.cpp"
```

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md).
