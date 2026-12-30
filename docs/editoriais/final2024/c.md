---
title: "Cindy's Christmas Challenge"
description: "Editorial em português de Cindy's Christmas Challenge, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Cindy's Christmas Challenge

<!-- editorial:final2024/c -->

## Enunciado resumido

Dados $R$, $B$ e uma string $S$ com letras `R`, `B` e `G`, responda a $W$ consultas. Cada uma dá um trecho $S_L \dots S_U$ e pede o menor número de operações (inserir, apagar ou trocar uma letra) para transformá-lo em $R$ letras `R` seguidas de $B$ letras `B`. **Limites:** $R, B \le 10^6$, $|S| \le 5 \cdot 10^5$ e $W \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Comece com uma letra só: quanto custa transformar $t$ caracteres em $x$ cópias de uma letra que aparece $c$ vezes entre eles?

??? dica "Dica 2"

    Corte o trecho em dois: a parte da esquerda vira os `R`, e a da direita, os `B`. O custo é uma soma de quatro termos $\max(\cdot, 0)$. O que acontece com cada um quando o corte anda uma posição para a direita?

??? dica "Dica 3"

    Olhe os termos dois a dois. Em quase todas as combinações, a soma só sobe ou só desce, e o melhor corte está numa ponta. Qual é a única exceção?

## Solução

**Uma letra só.** Para transformar $t$ caracteres em $x$ cópias de uma letra que aparece $c$ vezes neles, aproveitamos até $\min(c, x)$ caracteres. O resto custa $\max(t, x) - \min(c, x)$, que é o mesmo que

$$
\max(t - x, 0) + \max(x - c, 0):
$$

apagar o que sobra e completar as letras que faltam.

**Onde cortar.** Numa edição ótima, um prefixo do trecho vira os `R`, e o resto vira os `B`. Seja $k$ a posição do corte: a parte da esquerda tem comprimento $e$ e $r$ letras `R`; a da direita, comprimento $d$ e $b$ letras `B`. O custo é

$$
\max(e - R, 0) + \max(R - r, 0) + \max(d - B, 0) + \max(B - b, 0).
$$

Testar todos os cortes custa $\bigO{|S|}$ por consulta, o que é demais.

**Um passo para a direita.** Quando o corte passa por uma letra, cada termo que não é zero muda assim:

-   sobra à esquerda, $e - R$: aumenta $1$, sempre;

-   falta de `R`, $R - r$: diminui $1$ se a letra é `R`;

-   sobra à direita, $d - B$: diminui $1$, sempre;

-   falta de `B`, $B - b$: aumenta $1$ se a letra é `B`.

Se só há sobra à esquerda e falta de `R`, por exemplo, a soma muda $+1$ ou $0$: nunca desce. Conferindo as $16$ combinações, a soma é monótona em quase todas. A exceção é quando **faltam as duas letras** e as duas sobras estão na mesma situação (ambas positivas, com os passos se cancelando, ou ambas nulas). Aí a soma é uma constante mais

$$
h(k) = b_k - r_k,
$$

em que $b_k$ e $r_k$ são as quantidades de letras `B` e `R` nos $k$ primeiros caracteres de $S$.

**Os candidatos.** Cada termo vira zero, ou deixa de ser zero, num único ponto:

-   as sobras, em $k = L - 1 + R$ e $k = U - B$;

-   as faltas, no último corte com no máximo $R$ letras `R` à esquerda e no primeiro com no máximo $B$ letras `B` à direita. Uma busca binária nas somas de prefixos acha os dois.

Entre dois pontos seguidos, a combinação de termos é fixa. Se a soma é monótona, o mínimo está numa das pontas. Se não, é o mínimo de $h$ no intervalo, e uma *sparse table* o acha. As sobras estão na mesma situação exatamente entre os dois pontos delas, em qualquer ordem, então basta **uma** consulta. No fim, calcule o custo nas duas pontas do trecho, nos quatro pontos e no mínimo de $h$. Todo candidato é um corte de verdade, então nenhum dá um valor menor que a resposta.

**No primeiro exemplo.** Com $R = 3$, $B = 2$ e o trecho `BGR`, o corte no fim dá sobra $0$ e falta de $2$ letras `R` e de $2$ letras `B`: custo $4$, que é a resposta.

**Uma tentativa que falha.** Cortar sempre depois de $R$ caracteres não basta. Com $R = B = 2$ e o trecho `RBB`, esse corte dá $\texttt{RB} \mid \texttt{B}$, de custo $2$. O corte depois da primeira letra custa $1$: é só inserir um `R`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(|S| + W) \log |S|}$

**Memória:** $\bigO{|S| \log |S|}$

</div>

## Código

```cpp title="Cindy's Christmas Challenge"
--8<-- "editoriais/final2024/c.cpp"
```

**No guia:** Seções [6.2](../../06-programacao-dinamica/classicos.md) e [5.3](../../05-estruturas-de-dados/sparse-table.md).
