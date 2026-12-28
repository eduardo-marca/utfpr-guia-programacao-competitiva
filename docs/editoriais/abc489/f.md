---
title: "Koch Curve"
description: "Editorial em português de Koch Curve, do AtCoder Beginner Contest 489."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Koch Curve

<!-- editorial:abc489/f -->

## Enunciado resumido

São dados uma string $S$, formada por `F`, `L` e `R`, e os inteiros $K$ e $W$. Começamos com $T_0 = \texttt{F}$, e $T_{i+1}$ é $T_i$ com cada `F` trocado por $S$. Seja $T$ o prefixo de tamanho $W$ de $T_K$.

Uma pessoa está na origem, virada para o lado positivo do eixo $x$, e lê $T$ da esquerda para a direita: `F` anda uma unidade para a frente, `L` gira $60^\circ$ para a esquerda e `R` gira $60^\circ$ para a direita. Antes de começar, ela pode apagar de $T$ quantos `F` quiser. Qual é o menor número de `F` apagados para que ela termine na origem?

**Limites:** $1 \le \abs{S} \le 100$; $0 \le K \le 100$; $1 \le W \le 10^{18}$; $T_K$ tem pelo menos $W$ caracteres.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Apagar um `F` muda a direção dos outros? O que é preciso saber sobre $T$, além de quantos `F` são lidos em cada direção?

??? dica "Dica 2"

    Para obter essas contagens sem construir $T$, note que $T_i$ é $S$ com cada `F` trocado por $T_{i-1}$. Resuma cada $T_i$ em poucos números.

??? dica "Dica 3"

    Com as seis contagens na mão, escreva a condição de voltar à origem. Ela deixa um único número livre.

## Solução

O problema se divide em dois, ligados por seis números.

**O que importa em $T$.** Os giros não são apagados, então a direção de cada `F` é fixa. Além disso, a posição final é uma soma de vetores, e a ordem da soma não importa. Numeramos as direções de $0$ a $5$, em que $d$ aponta para o ângulo $60^\circ d$, e chamamos de $f_d$ a quantidade de `F` lidos na direção $d$. A resposta só depende de $f_0, \ldots, f_5$.

### Parte 1: calcular as seis contagens

$T_K$ pode ter $100^{100}$ caracteres, e mesmo o prefixo de $10^{18}$ não pode ser percorrido. Mas $T_i$ é formado por cópias de $T_{i-1}$ separadas por giros. Para cada $T_i$, lido a partir da direção $0$, guardamos um resumo com o tamanho, as seis contagens e o giro total.

Resumos se juntam com facilidade. Se a primeira parte termina na direção $g$, tudo o que a segunda faz na direção $d$ passa a acontecer na direção $(g + d) \bmod 6$. Juntando os resumos dos caracteres de $S$, com o resumo de $T_{i-1}$ no lugar de cada `F`, obtemos o de $T_i$.

Para o prefixo de tamanho $W$, percorremos $S$ no nível $K$ e juntamos os blocos inteiros enquanto cabem. O primeiro bloco que não cabe é um $T_{K-1}$ do qual só queremos um prefixo: descemos um nível e repetimos. São no máximo $K$ níveis com $\abs{S}$ caracteres cada.

Os números que passariam de $2 \cdot 10^{18}$ ficam parados nesse teto. Isso não afeta a resposta: um bloco desse tamanho nunca cabe inteiro no prefixo.

### Parte 2: apagar o mínimo

Seja $k_d \le f_d$ a quantidade de `F` *mantidos* na direção $d$, e $e_d$ o vetor unitário dessa direção. Os seis vetores são combinações de $e_0$ e $e_1$: $e_2 = e_1 - e_0$, e os outros três são os opostos, $e_3 = -e_0$, $e_4 = -e_1$ e $e_5 = -e_2$.

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc489/f-1.svg){ .diagrama }
</figure>

A soma dos movimentos mantidos é zero quando

$$
(k_0 - k_3)\,e_0 + (k_1 - k_4)\,e_1 + (k_2 - k_5)(e_1 - e_0) = 0.
$$

Como $e_0$ e $e_1$ são independentes, os dois coeficientes se anulam, e isso equivale a

$$
k_0 - k_3 \;=\; k_4 - k_1 \;=\; k_2 - k_5 \;=\; x
$$

para algum inteiro $x$. Em palavras: além de pares de movimentos opostos, o caminho fechado tem $\abs{x}$ triângulos, de um dos dois tipos do desenho.

**O custo de cada $x$.** Veja o par de direções opostas $0$ e $3$. A diferença atual é $D_1 = f_0 - f_3$, e queremos $x$. Cada `F` apagado muda a diferença em $1$, então são precisos pelo menos $\abs{x - D_1}$, e essa quantidade basta, apagando só do lado que sobra. Os outros pares são iguais, com $D_2 = f_4 - f_1$ e $D_3 = f_2 - f_5$. O custo total é

$$
C(x) = \abs{x - D_1} + \abs{x - D_2} + \abs{x - D_3}.
$$

**O melhor $x$.** Uma soma de distâncias a três pontos é mínima na *mediana* deles. Mas nem todo $x$ é possível: com $x > 0$, é preciso manter pelo menos $x$ movimentos em cada uma das direções $0$, $2$ e $4$; com $x < 0$, pelo menos $\abs{x}$ em $1$, $3$ e $5$. Logo,

$$
-\min(f_1, f_3, f_5) \;\le\; x \;\le\; \min(f_0, f_2, f_4).
$$

Como $C$ é convexa, se a mediana está fora desse intervalo, o melhor é o extremo mais próximo dela.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $S = \texttt{FLFRRFLF}$, $K = 3$ e $W = 148$, a parte 1 dá

    $$
    (f_0, f_1, f_2, f_3, f_4, f_5) = (20, 15, 6, 2, 6, 15).
    $$

    As diferenças são $D_1 = 20 - 2 = 18$, $D_2 = 6 - 15 = -9$ e $D_3 = 6 - 15 = -9$, com mediana $-9$. Mas $x = -9$ exigiria nove movimentos na direção $3$, e só há dois. O intervalo permitido é $-2 \le x \le 6$, e o extremo mais próximo de $-9$ é $x = -2$:

    $$
    C(-2) = 20 + 7 + 7 = 34.
    $$

    É a resposta do enunciado. Sem o limite, a conta daria $C(-9) = 27$, que é impossível.

<div class="complexidade" markdown>

**Tempo:** $\bigO{K \cdot \abs{S}}$

**Memória:** $\bigO{K + \abs{S}}$

</div>

## Código

```cpp title="Koch Curve"
--8<-- "editoriais/abc489/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar a mediana sem conferir se ela é permitida.

    -   Cancelar só os movimentos opostos e esquecer os triângulos. Para `FLLFLLF`, com $K = 1$ e $W = 7$, não é preciso apagar nada.

    -   Estourar o `long long`. O teto precisa ser aplicado depois de *cada* soma, e não só no fim de cada $T_i$.

    -   Usar `-1` para o giro à direita: em C++, o resto de um número negativo é negativo e viraria um índice inválido. O código usa $5$.

**No guia:** [Seção 4.4.4](../../04-paradigmas/gulosos.md#mediana) (mínimo de uma soma de distâncias), [Seção 4.5](../../04-paradigmas/divisao-conquista.md) (resolver partes e combinar) e [Seção 15.2](../../15-geometria/vetores.md) (soma de vetores).

**Testes:** os 3 exemplos oficiais, 4000 casos aleatórios com até 14 letras `F` no prefixo, contra todos os subconjuntos apagados, e um caso com $K = 100$ e $W = 10^{18}$. Sem envio ao juiz.
