---
title: "0s and 1s"
description: "Editorial em português de 0s and 1s, do Codeforces Round 1131 (Div. 3)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# 0s and 1s

<!-- editorial:cf2278/g -->

## Enunciado resumido

Uma árvore com $n$ vértices tem raiz no vértice $1$. O vértice $i$ tem um estado inicial $x_i$ e um estado desejado $y_i$, ambos $0$ ou $1$. Um pulso entra pela raiz e se propaga assim:

-   em um vértice com estado $0$, o estado vira $1$ e o pulso para ali;

-   em um vértice com estado $1$, o estado vira $0$ e cada filho recebe um pulso, que segue as mesmas regras. Numa folha, o pulso some.

Calcule o menor número de pulsos que leva todos os vértices ao estado desejado, módulo $998\,244\,353$, ou $-1$ se for impossível.

**Limites:** até $10^4$ casos de teste; $1 \le n \le 2 \cdot 10^5$; a soma dos $n$ é no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se um vértice recebe $P$ pulsos ao todo, em que estado termina e quantos pulsos manda para cada filho?

??? dica "Dica 2"

    Olhe a relação ao contrário: se os filhos precisam receber $C$ pulsos cada um, quantos o pai precisa receber? E uma folha, que valores de $P$ aceita?

??? dica "Dica 3"

    As condições têm a forma $P \equiv r \pmod{2^h}$. Quando dois irmãos de alturas diferentes são compatíveis? Como guardar um $r$ de até $200\,000$ bits?

## Solução

**Um vértice é um bit de contador.** Um vértice que recebe pulsos alterna entre $0$ e $1$, e manda um pulso adiante a cada passagem de $1$ para $0$. É o “vai um” da soma binária. Se ele começa em $x$, recebe $P$ pulsos e termina em $y$, cada filho recebe $C$ pulsos, com

$$
x + P = 2C + y, \qquad\text{ou seja,}\qquad P = 2C + (y - x).
$$

A ordem em que os pulsos chegam não importa, só o total. E *todos os filhos recebem o mesmo* $C$.

**O que cada subárvore exige.** Chame de altura $h$ o número de vértices no caminho mais longo do vértice até uma folha abaixo dele. Vamos mostrar que a subárvore fica correta exatamente quando

$$
P \equiv r \pmod{2^h}
$$

para um certo $r$, ou então nunca.

-   *Folha:* $h = 1$. Só a paridade importa, e $P \equiv y - x \pmod 2$.

-   *Vértice com filhos:* o valor $C$ precisa cumprir a exigência de todos os filhos. Se elas se combinam em $C \equiv s \pmod{2^{h-1}}$, então $P = 2C + (y - x)$ dá $P \equiv 2s + (y - x) \pmod{2^h}$.

**Combinar irmãos.** Considere $C \equiv r_1 \pmod{2^{h_1}}$ e $C \equiv r_2 \pmod{2^{h_2}}$, com $h_1 \ge h_2$. A primeira condição já determina os $h_2$ bits mais baixos de $C$. Se eles coincidem com $r_2$, a segunda condição é consequência da primeira e pode ser esquecida. Se não coincidem, nenhum $C$ serve, e a resposta é $-1$.

**A resposta.** Na raiz, o menor $P \ge 0$ com $P \equiv r \pmod{2^h}$ é o próprio $r$, com $0 \le r < 2^h$. Falta só ver que nenhum vértice receberia um número negativo de pulsos: se $P \ge 0$, a igualdade dá $2C = P + x - y \ge -1$, e, como $C$ é inteiro, $C \ge 0$.

**Guardar números enormes.** Representamos $r$ por seus bits em um vetor, com o **menos significativo no fim**. Subir um nível é calcular $2s + (y - x)$:

-   se $y - x = 0$, acrescentamos o bit $0$ no fim;

-   se $y - x = 1$, acrescentamos o bit $1$;

-   se $y - x = -1$, usamos $2s - 1 = 2(s - 1) + 1$: subtraímos $1$ de $s$ e acrescentamos o bit $1$. Para subtrair, os zeros do fim viram $1$ e o primeiro $1$ encontrado vira $0$. Se não há nenhum $1$, então $s = 0$, e o resultado é todo de uns, que é $-1$ módulo $2^{h-1}$.

**Por que é rápido.** Há dois custos a somar.

-   *Subtrações.* Cada zero que vira $1$ foi criado antes. Um vértice cria no máximo um zero: ou o que ele acrescenta, ou o da subtração. Logo, são no máximo $n$ mudanças de $0$ para $1$ em toda a execução.

-   *Comparações.* Ao juntar dois irmãos, comparamos tantos bits quantos tem o vetor *menor*, e ele é descartado. Cada bit acrescentado é descartado no máximo uma vez.

O total é $\bigO{n}$. A posse do vetor mais longo passa ao pai com `swap`, sem cópia.

**Por que as ideias ingênuas falham.** Em um caminho com $n$ vértices em $0$ e só a folha desejada em $1$, são necessários $2^{n-1}$ pulsos: simular é impossível. Também não dá para guardar $r$ só módulo $998\,244\,353$, porque a comparação entre irmãos precisa dos bits baixos.

!!! exemplo "Exemplo: uma árvore com 4 vértices"

    Em cada vértice, a figura mostra a passagem desejada $x \to y$ e, ao lado, a exigência sobre o número $P$ de pulsos recebidos.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2278/g-1.svg){ .diagrama }
    </figure>

    -   As folhas 3 e 4 precisam de um número ímpar de pulsos.

    -   O vértice 2 tem $y - x = -1$ e $s = 1$. Então $r = 2 \cdot 1 - 1 = 1$, módulo $4$. Em bits, $1$ vira $0$ na subtração, e acrescentamos $1$: $01$.

    -   Os irmãos 2 e 3 exigem $01$ e $1$. O último bit coincide, e fica $01$.

    -   A raiz tem $y - x = 0$: acrescentamos $0$ e obtemos $010$, isto é, $r = 2$.

    De fato, o primeiro pulso só muda a raiz para $1$. O segundo a devolve a $0$, muda o vértice 2 para $0$, e chegam pulsos às folhas 3 e 4.

!!! exemplo "Exemplo: a subtração com empréstimo"

    Um vértice $1 \to 0$ tem uma única filha, uma folha $0 \to 0$. A folha exige $C \equiv 0 \pmod 2$. O pai exige $P = 2C - 1 \equiv -1 \equiv 3 \pmod 4$. Em bits, $0$ vira $1$ na subtração, e acrescentamos $1$: $11$. São $3$ pulsos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="0s and 1s"
--8<-- "editoriais/cf2278/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Comparar os restos dos irmãos módulo $998\,244\,353$ ou exigir que sejam iguais. Só os bits em comum precisam coincidir.

    -   Alinhar os vetores pelo bit *mais* significativo. A comparação é feita a partir do fim, com `rbegin`.

    -   Usar DFS recursiva. A árvore pode ser um caminho com $2 \cdot 10^5$ vértices. O código usa a ordem da BFS ao contrário.

    -   Copiar o vetor do filho para o pai, o que custa $\bigO{n^2}$ em um caminho.

    -   Interromper a leitura da entrada quando a resposta é $-1$. Os dados do caso precisam ser lidos até o fim.

**No guia:** [Seção 8.1](../../08-arvores/propriedades.md), [Seção 10.3](../../10-teoria-dos-numeros/modular.md) e [Seção 8.8](../../08-arvores/small-to-large.md). Aqui a junção é pela altura: o custo é o tamanho do menor vetor, que é descartado, e por isso o total é linear, sem o fator $\log n$.

**Testes:** o exemplo oficial (5 casos), $6000$ árvores aleatórias com $n \le 8$ contra a simulação dos pulsos, e três casos com $n = 2 \cdot 10^5$: dois caminhos e uma estrela. Sem envio ao juiz.
