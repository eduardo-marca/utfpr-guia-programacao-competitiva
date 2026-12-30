---
title: "Investigating Quadradômeda"
description: "Editorial em português de Investigating Quadradômeda, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Investigating Quadradômeda

<!-- editorial:sbc2025/i -->

## Enunciado resumido

Uma nave visita $n$ estrelas em ordem. Estrelas seguidas têm uma coordenada igual, então a distância $d_i$ entre elas é inteira. A nave orbita a estrela $i$ num círculo de raio inteiro $r_i \ge 1$, menor que $d_i$, e passa para a órbita da próxima no ponto da órbita mais próximo dela. Qual é o maior $r_1$ possível, ou $-1$ se a viagem não é possível? **Limites:** $2 \le n \le 10^5$; coordenadas até $10^9$ em módulo.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Desenhe duas estrelas seguidas e as duas órbitas. Que relação há entre $r_i$, $r_{i+1}$ e $d_i$?

??? dica "Dica 2"

    Quantos raios você pode escolher livremente? Escreva todos em função de $r_1$ e veja o que cada limite diz sobre ele.

## Solução

**Desenhe duas estrelas.** O ponto da órbita $i$ mais próximo da estrela $i + 1$ está no segmento entre elas, a $r_i$ de uma e a $d_i - r_i$ da outra. A nova órbita passa por ele, logo

$$
r_{i+1} = d_i - r_i.
$$

Só há uma escolha, a de $r_1$: todos os outros raios decorrem dela.

**Uma variável.** Cada raio tem a forma $r_i = \pm r_1 + c_i$, com o sinal alternando. A condição $1 \le r_i \le d_i - 1$ vira um intervalo para $r_1$. Faça a interseção de todos e responda o extremo direito, ou $-1$ se ela for vazia. No exemplo com distâncias $4, 4, 3$, os raios são $r_1$, $4 - r_1$, $r_1$ e $3 - r_1$, e a resposta é $2$. A condição do último raio, $r_n \ge 1$, já está em $r_{n-1} \le d_{n-1} - 1$.

**Cuidado.** As constantes $c_i$ podem chegar a cerca de $10^{14}$: use `long long`. Testar os valores de $r_1$ um a um não cabe no tempo, pois são até $2 \cdot 10^9$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Investigating Quadradômeda"
--8<-- "editoriais/sbc2025/i.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).
