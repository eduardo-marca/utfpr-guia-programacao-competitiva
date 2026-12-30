---
title: "Emergency Rations"
description: "Editorial em português de Emergency Rations, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Emergency Rations

<!-- editorial:final2025/e -->

## Enunciado resumido

Há um conjunto de caixas com rações. Num dia, ou se esvazia uma caixa, ou se tira uma ração de cada caixa não vazia. Depois de cada uma de $Q$ mudanças (entra ou sai uma caixa com $c$ rações), diga em quantos dias, no mínimo, dá para esvaziar tudo. **Limites:** $Q \le 3 \cdot 10^5$; $c \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A ordem dos dias importa? Fixe quantos dias são do tipo que tira uma ração de cada caixa.

??? dica "Dica 2"

    Com $t$ desses dias, quantos dias a mais são necessários? Que valores de $t$ vale a pena testar?

??? dica "Dica 3"

    Quando entra uma caixa com $c$ rações, a conta de quais $t$ muda? Que estrutura faz isso e devolve o mínimo?

## Solução

**Fixe os dias coletivos.** Se em $t$ dias se tira uma ração de cada caixa, as que têm até $t$ rações se esvaziam sozinhas, e cada uma das outras precisa de um dia só para ela. A ordem não importa. A resposta é

$$
\min_{t \ge 0} \; \bigl(t + \text{quantidade de caixas com mais de } t
\text{ rações}\bigr).
$$

**Quais $t$ interessam?** O segundo termo só diminui quando $t$ alcança o tamanho de uma caixa. Entre dois tamanhos, aumentar $t$ só piora. Bastam $t = 0$ e os tamanhos que aparecem na entrada, conhecidos de antemão se lermos tudo antes: são até $Q + 1$ candidatos.

**Cada mudança é uma soma em intervalo.** Uma caixa com $c$ rações soma $1$ a todos os candidatos $t < c$, e tirá-la subtrai $1$. Queremos o mínimo global: *segment tree* com soma em intervalo e mínimo.

**Versão curta.** Como o intervalo é sempre um prefixo e a consulta é sempre global, não é preciso propagar nada. Suba da folha até a raiz e, quando o nó for filho da direita, some no irmão da esquerda.

**Uma tentativa que falha.** Recalcular o mínimo percorrendo os tamanhos em ordem, a cada mudança, é quadrático. E o melhor $t$ pode pular de um extremo a outro com uma única caixa, então também não dá para procurá-lo só perto do anterior.

<div class="complexidade" markdown>

**Tempo:** $\bigO{Q \log Q}$

**Memória:** $\bigO{Q}$

</div>

## Código

```cpp title="Emergency Rations"
--8<-- "editoriais/final2025/e.cpp"
```

**No guia:** Seções [5.6](../../05-estruturas-de-dados/segtree-lazy.md) e [16.2](../../16-topicos-adicionais/offline.md).
