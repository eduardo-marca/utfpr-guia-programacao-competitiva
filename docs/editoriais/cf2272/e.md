---
title: "Memory Cell Interception"
description: "Editorial em português de Memory Cell Interception, do Codeforces Round 1130 (Div. 2)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Memory Cell Interception

<!-- editorial:cf2272/e -->

## Enunciado resumido

Duas *threads* compartilham uma célula de memória, que começa com o valor $0$. A primeira executa a sequência $s$, de tamanho $n$, e a segunda, a sequência $t$, de tamanho $m$. Cada comando é `R` (leitura) ou `W` (escrita). Os comandos de cada *thread* são executados na ordem, mas as duas podem se intercalar de qualquer jeito.

O comando executado na posição $i$ da ordem global tem instante $i$. Uma escrita no instante $i$ grava o valor $i$ na célula, e uma leitura lê o valor gravado no momento. Para cada `R` de $s$ e de $t$, calcule quantos valores diferentes ele pode ler, considerando todas as intercalações.

**Limites:** até $10^4$ casos de teste; $1 \le n, m \le 2 \cdot 10^5$; cada sequência tem pelo menos um `R`; a soma dos $n$ e a soma dos $m$ são, cada uma, no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O valor lido é o instante da última escrita antes da leitura. De qual das duas sequências ela pode vir?

??? dica "Dica 2"

    Se a última escrita é o $b$-ésimo comando de $t$, o instante dela é $b$ mais o número de comandos de $s$ já executados. Quais são os valores possíveis para esse número?

??? dica "Dica 3"

    Para cada escrita, os valores possíveis formam um intervalo. Como contar o tamanho da união sem percorrer todas as escritas de $t$ para cada leitura?

## Solução

Por simetria, tratamos só as leituras de $s$; para as de $t$, trocamos os papéis. Considere a leitura na posição $i$ de $s$. Seja $a$ a posição da última escrita de $s$ antes de $i$, com $a = 0$ se não há nenhuma. Os comandos de $s$ entre $a$ e $i$ são todos leituras.

**Caso 1: o valor vem de $s$.** Só pode ser a escrita da posição $a$, com $a > 0$. Se $j$ comandos de $t$ foram executados antes dela, o instante é $a + j$. Qualquer $j$ de $0$ a $m$ é possível: executamos o resto de $s$ até a leitura logo depois. Os valores são o intervalo $[a, a + m]$.

**Caso 2: o valor vem de $t$.** Suponha que é a escrita da posição $b$ de $t$. Se $c$ comandos de $s$ vieram antes dela, o instante é $b + c$. A escrita $a$ não pode vir depois, então $c \ge a$, e a leitura ainda não aconteceu, então $c \le i - 1$. Qualquer $c$ nessa faixa funciona. Os valores são o intervalo $[b + a, b + i - 1]$.

**Caso 3: ninguém escreveu.** Lê-se $0$, o que só é possível quando $a = 0$: executamos $s$ até a leitura antes de $t$ começar.

**Juntando os casos com $a > 0$.** Os intervalos do caso 2 começam em $b + a \le a + m$, dentro do intervalo do caso 1. A união é, portanto, um intervalo só, que começa em $a$. O fim é o maior dos fins, e basta olhar a última escrita $B$ de $t$:

$$
\text{resposta} = \max(a + m,\; B + i - 1) - a + 1.
$$

Sem escritas em $t$, a resposta é $m + 1$.

**Juntando os casos com $a = 0$.** Sobram o valor $0$ e a união das janelas $[b, b + i - 1]$, uma para cada escrita $b$ de $t$, todas de tamanho $i$. Sejam $b_1 < b_2 < \cdots < b_r$ essas escritas. Cada janela contribui com os valores que vêm antes do início da próxima, e a última contribui inteira:

$$
\text{resposta} = 1 + \sum_{j=1}^{r-1} \min(b_{j+1} - b_j,\; i) + i.
$$

Sem escritas em $t$, a resposta é $1$.

**A soma, sem refazê-la.** Quando $i$ passa a $i + 1$, a parcela $\min(d, i)$ cresce $1$ se $d \ge i + 1$, e não muda se $d \le i$. Guardamos quantas distâncias $d$ existem de cada tamanho e mantemos o número das que ainda são grandes o bastante. Cada passo custa $\bigO{1}$.

**Por que as ideias ingênuas falham.** Enumerar as intercalações é inviável, pois são $\binom{n+m}{n}$. Somar os tamanhos das janelas conta valores repetidos quando elas se sobrepõem. E percorrer todas as escritas de $t$ para cada leitura de $s$ custa $\bigO{nm}$.

!!! exemplo "Exemplo: janelas com sobreposição"

    Sejam $s = \texttt{RRRR}$ e $t = \texttt{WRRW}$. Não há escrita em $s$, e as de $t$ estão em $b = 1$ e $b = 4$, a distância $3$. Para as leituras $i = 2$ e $i = 4$, as janelas são:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2272/e-1.svg){ .diagrama }
    </figure>

    Para $i = 2$, a resposta é $1 + \min(3, 2) + 2 = 5$. Para $i = 4$, as janelas se sobrepõem no $4$, e a resposta é $1 + \min(3, 4) + 4 = 8$.

!!! exemplo "Exemplo: terceiro caso do exemplo oficial"

    Em $s = \texttt{WRW}$ e $t = \texttt{RWR}$, a leitura de $s$ tem $i = 2$, $a = 1$, $m = 3$ e $B = 2$. A resposta é $\max(1 + 3,\, 2 + 2 - 1) - 1 + 1 = 4$. Para $t$, trocamos os papéis: as escritas de $s$ estão em $1$ e $3$. A primeira leitura tem $a = 0$ e $i = 1$, e a resposta é $1 + \min(2, 1) + 1 = 3$. A segunda tem $a = 2$ e $i = 3$, e a resposta é $\max(2 + 3,\, 3 + 3 - 1) - 2 + 1 = 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

## Código

```cpp title="Memory Cell Interception"
--8<-- "editoriais/cf2272/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar o valor $0$ quando já houve uma escrita em $s$ antes da leitura. Ele só é possível com $a = 0$.

    -   Esquecer o trecho além de $a + m$. Uma escrita tardia de $t$ pode acontecer depois de todas as leituras de $s$ entre $a$ e $i$, e o instante dela passa de $a + m$.

    -   Atualizar o contador de distâncias só nas leituras. Ele acompanha $i$ e deve avançar em toda posição.

    -   Imprimir as duas respostas na mesma linha. A primeira linha é de $s$ e a segunda, de $t$.

**No guia:** [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md) e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md), cuja ideia de acumular em vez de recalcular é a mesma usada na soma dos mínimos.

**Testes:** o exemplo oficial, todos os pares de sequências com $n, m \le 5$ contra a simulação de todas as intercalações e um caso com $n = m = 2 \cdot 10^5$. Sem envio ao juiz.
