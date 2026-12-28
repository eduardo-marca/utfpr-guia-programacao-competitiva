---
title: "Stakes and Shapes"
description: "Editorial em português de Stakes and Shapes, do Codeforces Round 1131 (Div. 3)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Stakes and Shapes

<!-- editorial:cf2278/b -->

## Enunciado resumido

Alice e Bob vão jogar $x + y + z$ rodadas de pedra (`R`), tesoura (`S`) e papel (`P`). Bob sabe que Alice jogará pedra $x$ vezes, tesoura $y$ vezes e papel $z$ vezes, mas não sabe em que ordem. Escolha de antemão todas as jogadas de Bob, de modo que, em qualquer ordem de Alice, ele vença pelo menos tantas rodadas quanto ela. A resposta sempre existe, e qualquer uma válida é aceita.

**Limites:** até $1000$ casos de teste; $0 \le x, y, z \le 100$; $x + y + z > 0$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A dificuldade está em não saber a ordem de Alice. Que tipo de sequência de Bob dá o mesmo resultado em todas as ordens?

??? dica "Dica 2"

    Se Bob joga sempre pedra, quantas rodadas ele vence e quantas perde?

??? dica "Dica 3"

    Faça a mesma conta para tesoura e para papel. As três opções podem ser ruins ao mesmo tempo?

## Solução

**Eliminar a ordem.** Se Bob repete a mesma jogada em todas as rodadas, a ordem de Alice deixa de importar. Só contam as quantidades:

| Bob joga sempre | vence | perde | serve quando |
|---|---|---|---|
| pedra (`R`) | $y$ | $z$ | $y \ge z$ |
| tesoura (`S`) | $z$ | $x$ | $z \ge x$ |
| papel (`P`) | $x$ | $y$ | $x \ge y$ |

**Uma das três sempre serve.** Se nenhuma servisse, teríamos $y < z$, $z < x$ e $x < y$. Juntando, $y < z < x < y$, o que é impossível. Basta testar as condições e usar a primeira verdadeira.

**Uma ideia que falha.** É tentador responder a cada jogada de Alice com a que a vence: $x$ papéis, $y$ pedras e $z$ tesouras. Isso só funciona se as ordens coincidirem. Com $x = y = 1$ e $z = 0$, Bob jogaria `PR`. Se Alice jogar `SR`, ela vence a primeira rodada e empata a segunda.

!!! exemplo "Exemplo: segundo caso do exemplo oficial"

    Com $x = 1$, $y = 1$ e $z = 2$, jogar sempre pedra venceria $1$ e perderia $2$. Jogar sempre tesoura vence $z = 2$ e perde $x = 1$. O programa imprime `SSSS`. O enunciado mostra `SPSS`, que também é válida.

<div class="complexidade" markdown>

**Tempo:** $\bigO{x + y + z}$

**Memória:** $\bigO{x + y + z}$

</div>

## Código

```cpp title="Stakes and Shapes"
--8<-- "editoriais/cf2278/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Trocar a ordem da entrada: $x$ é pedra, $y$ é *tesoura* e $z$ é papel.

    -   Confundir as letras da saída: `S` é tesoura (*scissors*) e `P` é papel (*paper*).

    -   Estranhar que a saída seja diferente da do exemplo. Há várias respostas, e o juiz aceita qualquer uma válida.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md) (problemas construtivos).

**Testes:** o verificador confere a saída contra todas as ordens de Alice para $x + y + z \le 7$ e, para todos os $x, y, z \le 100$, compara vitórias e derrotas. Sem envio ao juiz.
