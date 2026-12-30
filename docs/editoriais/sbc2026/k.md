---
title: "Contingência"
description: "Editorial em português de Contingência, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Contingência

<!-- editorial:sbc2026/k -->

## Enunciado resumido

Um armazém tem $C_i$ peças do tipo $i$, e a fábrica precisa de $K_i$ de cada tipo. Um robô retira peças sem ver o tipo. Quantas retiradas garantem todas as metas, mesmo no pior caso? Imprima $-1$ se for impossível. **Limites:** $N \le 2 \cdot 10^5$; $1 \le C_i, K_i \le 10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O robô não escolhe as peças. Que retirada é a mais azarada possível?

??? dica "Dica 2"

    Fixe o tipo $i$. Qual é a maior quantidade de peças que ainda deixa esse tipo abaixo da meta?

## Solução

**Pense no que dá errado.** A retirada falha se algum tipo $i$ fica com no máximo $K_i - 1$ peças. A maior retirada que ainda falha por causa de $i$ leva todas as peças dos outros tipos e $K_i - 1$ dele. Com uma peça a mais, o tipo $i$ está garantido:

$$
\Bigl(\sum_j C_j\Bigr) - C_i + K_i.
$$

O pior caso é o tipo que dá o maior valor, ou seja, o de menor folga $C_i - K_i$. A resposta é a soma de todos os $C_j$ menos a menor folga. No exemplo, $60 - \min(8, 15, 20) = 52$.

**Impossível.** Se alguma folga é negativa, nem o estoque inteiro basta.

**Erro comum.** Somar os $K_i$, ou só os $K_i - 1$, trata o robô como se ele escolhesse as peças. No pior caso, ele esvazia os tipos que não interessam. A soma chega a $2 \cdot 10^9$: use `long long`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Contingência"
--8<-- "editoriais/sbc2026/k.cpp"
```

**No guia:** [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md).
