---
title: "Circle Lattice Points"
description: "Editorial em português de Circle Lattice Points, do AtCoder Beginner Contest 191, problema D."
problema: https://atcoder.jp/contests/abc191/tasks/abc191_d
---

# Circle Lattice Points

<!-- editorial:problema -->

## Enunciado resumido

Um círculo tem centro $(X, Y)$ e raio $R$. Quantos pontos de coordenadas inteiras estão dentro dele ou na borda?

**Limites:** $|X|, |Y| \le 10^5$ e $0 < R \le 10^5$, com até quatro casas decimais. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Há até cerca de $3 \cdot 10^{10}$ pontos. Dá para contar uma coluna inteira de uma vez?

??? dica "Dica 2"

    Fixado o $x$, quais valores de $y$ estão no círculo?

??? dica "Dica 3"

    Um ponto exatamente na borda conta. O que pode dar errado com `double`? Os dados têm no máximo quatro casas.

## Solução

**Uma coluna por vez.** Fixe um $x$ inteiro. Os pontos do círculo nessa coluna têm

$$|y - Y| \le \sqrt{R^2 - (x - X)^2} = s$$

São os inteiros entre $Y - s$ e $Y + s$. Há no máximo $2 \cdot 10^5 + 1$ colunas, e cada uma se conta em uma conta só.

**O perigo.** Um ponto na borda conta, e o `double` pode errar por um fio: um número como 0,1 não tem representação exata, e $s$ pode sair um pouco menor que um inteiro.

**Só inteiros.** Os dados têm até quatro casas decimais. Multiplique tudo por $10^4$, e $X$, $Y$ e $R$ viram inteiros. Os pontos procurados passam a ser os múltiplos de $10^4$.

- $R^2$ chega a $10^{18}$ e cabe em `long long`.
- $s$ pode ser trocado pela raiz quadrada **inteira**, arredondada para baixo: se $|y - Y|$ é inteiro, ser no máximo $s$ ou no máximo a parte inteira de $s$ é a mesma coisa.
- A função de raiz parte de `sqrtl` e corrige o resultado com multiplicações inteiras.

**Múltiplos em um intervalo.** A quantidade de múltiplos de $E = 10^4$ entre $a$ e $b$ é $\lfloor b / E \rfloor - \lfloor (a - 1) / E \rfloor$. A divisão do C++ arredonda em direção ao zero, e por isso o código tem uma função para arredondar negativos para baixo.

<figure class="figura" markdown="span">
![Círculo de centro (0,2; 0,8) e raio 1,1. Os pontos inteiros dentro dele são (0, 0), (0, 1) e (1, 1).](../../assets/figuras/editoriais/problemas/abc191-d.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: centro (0,2; 0,8) e raio 1,1"

    | $x$ | $s$ | Intervalo de $y$ | Inteiros |
    |---:|---:|---|---:|
    | 0 | 1,08 | de −0,28 a 1,88 | 0 e 1 |
    | 1 | 0,75 | de 0,05 a 1,55 | 1 |

    As colunas −1 e 2 estão a mais de 1,1 do centro. São 3 pontos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{R}$

**Memória:** $\bigO{1}$

</div>

Ler como `double` e usar `llround` é seguro: o erro da leitura é muito menor que meia unidade depois de multiplicar por $10^4$.

## Código

```cpp title="Circle Lattice Points"
--8<-- "editoriais/problemas/abc191-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar um valor pequeno, como $10^{-9}$, e torcer. Com raios de $10^5$, a folga certa é difícil de escolher.

    -   Converter com `(long long)(v * 10000)`, que corta em vez de arredondar: 0,29 pode virar 2899.

    -   Dividir negativos com `/` e achar que arredonda para baixo.

**No guia:** [Seção 15.1](../../15-geometria/precisao.md) (precisão numérica).

**Testes:** os 3 casos oficiais, 300 casos pequenos contra o teste de todos os pontos e três casos com raio perto de $10^5$ contra outra conta inteira (0,01 s). Sem envio ao juiz.
