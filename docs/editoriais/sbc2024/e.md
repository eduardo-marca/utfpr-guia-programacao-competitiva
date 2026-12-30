---
title: "Estojo de Joias"
description: "Editorial em português de Estojo de Joias, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Estojo de Joias

<!-- editorial:sbc2024/e -->

## Enunciado resumido

Uma matriz $n \times n$ tinha linhas e colunas estritamente crescentes e foi girada. Quantas rotações de $90$ graus no sentido anti-horário, no mínimo, a devolvem à posição original? **Limites:** $2 \le n \le 50$; valores até $10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Na posição original, onde está o menor valor da matriz?

??? dica "Dica 2"

    Em que canto ele está agora? Quantas rotações o levam de volta?

## Solução

Girar e testar a matriz inteira funciona, mas há um caminho mais curto. Na posição original, o menor valor está no canto superior esquerdo. Basta ver em que canto ele está agora: uma rotação anti-horária leva o canto superior direito ao superior esquerdo, então as respostas são $0$ (superior esquerdo), $1$ (superior direito), $2$ (inferior direito) e $3$ (inferior esquerdo).

Não há empate: como as linhas e colunas são estritamente crescentes, o menor valor é único.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2} \text{ (leitura)}$

**Memória:** $\bigO{n^2}$

</div>

## Código

```cpp title="Estojo de Joias"
--8<-- "editoriais/sbc2024/e.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).
