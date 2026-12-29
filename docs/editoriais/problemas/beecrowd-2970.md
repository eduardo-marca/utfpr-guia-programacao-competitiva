---
title: "Keep Calm e Venda Balões"
description: "Editorial em português de Keep Calm e Venda Balões, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2970
---

# Keep Calm e Venda Balões

<!-- editorial:problema -->

## Enunciado resumido

Uma rua tem $N$ casas de cada lado, como uma matriz $2 \times N$. Um vendedor quer visitar cada casa exatamente uma vez, começando em qualquer uma e indo sempre para uma casa vizinha na horizontal, na vertical ou na diagonal. Conte de quantas maneiras ele pode fazer isso, módulo $10^9 + 7$.

**Limites:** $1 \le N \le 10^9$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro um caso menor: ele começa numa das quatro casas dos cantos. O que ele pode fazer na primeira coluna?

??? dica "Dica 2"

    Ao sair de um canto, ou ele fecha a primeira coluna logo, ou a deixa para depois. Se deixar, quando ainda consegue voltar a ela?

??? dica "Dica 3"

    Quem começa numa coluna do meio precisa acabar um dos lados por completo antes de ir para o outro. Isso usa a contagem do canto dos dois lados.

## Solução

**Por que a ideia ingênua falha.** O número de caminhos cresce exponencialmente, e $N$ chega a $10^9$. Precisamos de uma recorrência com poucos valores e de um jeito rápido de avançá-la.

### Começar em um canto

Seja $c_n$ o número de maneiras de visitar uma rua de $n$ colunas a partir de um canto fixo. As duas casas da coluna seguinte são vizinhas da atual, então avançar uma coluna sempre dá $2$ opções. Há três tipos de caminho:

<figure class="figura" markdown="span">
![Três desenhos de uma rua com 4 colunas. No primeiro, o caminho visita as duas casas da primeira coluna e segue. No segundo, vai até o fim da rua e volta, terminando embaixo da saída. No terceiro, vai à segunda coluna, volta à primeira, retorna à segunda e segue.](../../assets/figuras/editoriais/problemas/beecrowd-2970.svg){ .diagrama }
</figure>

1. **Fecha a coluna.** Vai para a outra casa da mesma coluna e depois entra na próxima, por $2$ casas possíveis. O resto é um problema de canto com $n - 1$ colunas: $2 c_{n-1}$.
2. **Vai e volta.** Deixa a outra casa da primeira coluna para o final. Na ida, escolhe uma casa em cada uma das $n - 1$ colunas seguintes. Na volta, só resta a outra casa de cada uma: $2^{n-1}$.
3. **Fecha duas colunas.** Vai a uma das $2$ casas da segunda coluna, volta à primeira, passa pela casa que falta na segunda e entra na terceira, por $2$ casas: $4 c_{n-2}$.

Não há outros. Se ele passa da segunda coluna sem ter fechado a primeira, precisa voltar a ela, e só consegue passando pela casa que restou na segunda. Isso o obriga a visitar todo o lado direito antes, que é o tipo 2.

$$
c_1 = 1, \qquad c_2 = 6, \qquad c_n = 2 c_{n-1} + 4 c_{n-2} + 2^{n-1} \;\; (n \ge 3).
$$

### Começar no meio

Suponha que ele começa em uma coluna com $e \ge 1$ colunas à esquerda e $d \ge 1$ à direita. Se ele fosse logo para a outra casa da sua coluna, um dos lados ficaria sem acesso. Então ele visita um lado inteiro, indo e voltando, retorna à outra casa da coluna e segue para o lado que falta:

- esquerda primeiro: $2^e$ maneiras de ir e voltar, e depois $2 c_d$;
- direita primeiro: $2^d \cdot 2 c_e$.

### Somar tudo

São $4$ cantos e $2$ casas em cada coluna do meio. As duas ordens são simétricas, e a soma fica

$$
\text{total}_n = 4 c_n + 8 s_n, \qquad s_n = \sum_{e=1}^{n-2} 2^e \, c_{n-1-e}.
$$

A soma $s_n$ também tem recorrência: ao passar de $n$ para $n + 1$, cada termo ganha um fator $2$, e aparece um termo novo. Logo $s_{n+1} = 2 s_n + 2 c_{n-1}$, com $s_2 = 0$.

### Avançar rápido

O estado $(c_n, c_{n-1}, 2^n, s_n)$ determina o próximo por uma multiplicação de matriz $4 \times 4$:

$$
\begin{pmatrix} c_{n+1} \\ c_n \\ 2^{n+1} \\ s_{n+1} \end{pmatrix} =
\begin{pmatrix} 2 & 4 & 1 & 0 \\ 1 & 0 & 0 & 0 \\ 0 & 0 & 2 & 0 \\ 0 & 2 & 0 & 2 \end{pmatrix}
\begin{pmatrix} c_n \\ c_{n-1} \\ 2^n \\ s_n \end{pmatrix}.
$$

Com exponenciação de matrizes, são cerca de $30$ passos para $N = 10^9$. O caso $N = 1$ é à parte: há duas casas e $2$ maneiras.

!!! exemplo "Exemplo: os primeiros valores"

    | $n$ | $c_n$ | $s_n$ | $4 c_n + 8 s_n$ |
    |---|---|---|---|
    | 2 | $6$ | $0$ | $24$ |
    | 3 | $2 \cdot 6 + 4 \cdot 1 + 4 = 20$ | $2 \cdot 0 + 2 \cdot 1 = 2$ | $80 + 16 = 96$ |
    | 4 | $2 \cdot 20 + 4 \cdot 6 + 8 = 72$ | $2 \cdot 2 + 2 \cdot 6 = 16$ | $288 + 128 = 416$ |

    São os três primeiros exemplos da prova.

<div class="complexidade" markdown>

**Tempo:** $\bigO{4^3 \log N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Keep Calm e Venda Balões"
--8<-- "editoriais/problemas/beecrowd-2970.cpp"
```

!!! cuidado "Erros comuns"

    -   Multiplicar o resultado do canto por $2N$, como se toda casa inicial fosse igual.

    -   Aplicar a fórmula com $N = 1$. Os quatro cantos são só duas casas.

    -   Usar $c_0 = 1$ na recorrência. Ela daria $c_2 = 8$. O certo é começar em $c_1$ e $c_2$.

    -   Esquecer o tipo 3. A contagem de $n = 3$ já sai errada, $16$ no lugar de $20$, e uma força bruta pequena mostra isso.

**No guia:** [Seção 12.1](../../12-matrizes-e-polinomios/matrizes.md) (exponenciação de matrizes) e [Seção 6.1](../../06-programacao-dinamica/fundamentos.md) (como definir estados).

**Testes:** os 4 exemplos oficiais, a contagem de todos os caminhos para $N$ de $1$ a $6$ e a recorrência avançada passo a passo até $N = 200\,000$. Sem envio ao juiz.
