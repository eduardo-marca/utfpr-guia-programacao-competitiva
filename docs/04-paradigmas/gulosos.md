# Algoritmos gulosos

<!-- apostila:inicio -->

Um **algoritmo guloso** (*greedy*) constrói a solução tomando, a cada passo, a decisão que parece melhor *naquele momento*, sem nunca voltar atrás. Algoritmos gulosos são simples e rápidos (geralmente uma ordenação e um laço), mas a dificuldade está em saber se a escolha local leva ao ótimo global. Muitas estratégias gulosas “óbvias” estão erradas.

## Escalonamento de intervalos

**Problema.** Dados $n$ intervalos (por exemplo, filmes com horário de início e de fim), escolha o maior número possível de intervalos sem sobreposição.

Três escolhas gulosas parecem razoáveis: o intervalo mais curto, o que começa primeiro, ou o que termina primeiro. Só a última é correta. O intervalo que começa primeiro pode ser enorme e bloquear todos os outros; o mais curto pode cruzar dois intervalos que, juntos, seriam melhores.

!!! ideia "Ideia principal"

    Ordene pelo fim e escolha sempre o intervalo que termina primeiro entre os compatíveis com os já escolhidos: ele deixa o máximo de tempo livre para os demais.

A [Figura 4.1](#fig-intervalos) mostra a escolha num exemplo.

<figure class="figura" markdown="span" id="fig-intervalos">
![Intervalos em ordem de fim. O guloso escolhe os destacados, B, D e F. Começar por A, o que começa primeiro, bloquearia B, C e D e deixaria só mais um intervalo.](../assets/figuras/04-paradigmas/intervalos.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 4.1.</strong> Intervalos em ordem de fim. O guloso escolhe os destacados, $B$, $D$ e $F$. Começar por $A$, o que começa primeiro, bloquearia $B$, $C$ e $D$ e deixaria só mais um intervalo.</figcaption>
</figure>

!!! teorema "Teorema 4.1"

    Escolher sempre o intervalo compatível que termina primeiro produz um conjunto de tamanho máximo.

??? prova "Demonstração"

    Seja $g_1$ o intervalo que termina primeiro e $O$ uma solução ótima qualquer. Seja $o_1$ o intervalo de $O$ que termina primeiro. Como $\mathit{fim}(g_1) \le \mathit{fim}(o_1)$, trocar $o_1$ por $g_1$ em $O$ não cria sobreposições: todo outro intervalo de $O$ começa depois do fim de $o_1$, logo depois do fim de $g_1$. Obtemos uma solução ótima que contém $g_1$. Removendo $g_1$ e os intervalos incompatíveis com ele, o mesmo argumento se aplica ao problema restante, por indução.

Esse é o **argumento de troca**, a forma mais comum de provar um algoritmo guloso: pegue uma solução ótima qualquer, mostre que ela pode ser transformada, sem piorar, para fazer a mesma escolha que o guloso, e repita.

## Troco com moedas

**Problema.** Dadas moedas de valores $c_1 > c_2 > \cdots > c_k = 1$ (em quantidade ilimitada), pague o valor $v$ com o menor número de moedas.

O guloso usa sempre a maior moeda possível. Para o sistema de moedas brasileiro ($100, 50, 25, 10, 5, 1$ centavos), ele está correto. Mas **não** em geral: com moedas $\{4, 3, 1\}$ e $v = 6$, o guloso escolhe $4 + 1 + 1$ (três moedas), enquanto $3 + 3$ usa duas. Para um conjunto qualquer de moedas, a solução correta é uma programação dinâmica ([Seção 6.2](../06-programacao-dinamica/classicos.md)).

## Tarefas e prazos

**Problema.** (CSES *Tasks and Deadlines*) Há $n$ tarefas; a tarefa $i$ dura $d_i$ e tem prazo $p_i$. Todas devem ser feitas, uma de cada vez, a partir do instante $0$. Terminar a tarefa $i$ no instante $f_i$ rende $p_i - f_i$ (que pode ser negativo). Maximize o total.

O total é $\sum p_i - \sum f_i$, e $\sum p_i$ não depende da ordem: o problema é minimizar a soma dos instantes de término. Se duas tarefas consecutivas estão com a mais longa primeiro, trocá-las diminui o término da primeira posição e mantém o da segunda, então a soma diminui (argumento de troca). Logo a ordem ótima é por *duração crescente*; os prazos não influenciam a ordem.

<a id="cod-gulosos" class="ancora"></a>

```cpp title="Código 4.5 · Escalonamento de intervalos, troco e tarefas com prazos"
--8<-- "04-paradigmas/gulosos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## A mediana e a soma de distâncias { #mediana }

**Problema.** Há $n$ pessoas nos pontos $a_1, \ldots, a_n$ de uma reta. Em que ponto $x$ elas devem se encontrar para que a soma das distâncias $\sum \abs{x - a_i}$ seja a menor possível?

!!! ideia "Ideia principal"

    O melhor ponto é a *mediana*, e não a média: andar com $x$ na direção em que está a maioria das pessoas sempre compensa.

Com $e$ pontos à esquerda de $x$ e $d$ à direita, mover $x$ um pouco para a direita soma o passo $e$ vezes e o desconta $d$ vezes: melhora enquanto $d > e$. O equilíbrio ocorre quando metade dos pontos está de cada lado.

!!! teorema "Teorema 4.2"

    Com $a_1 \le \cdots \le a_n$, a soma $\sum \abs{x - a_i}$ é mínima em qualquer mediana: em $a_{(n+1)/2}$, se $n$ é ímpar, e em qualquer ponto de $[a_{n/2},\, a_{n/2+1}]$, se $n$ é par.

??? prova "Demonstração"

    Junte os pontos em pares: o primeiro com o último, o segundo com o penúltimo e assim por diante. Para um par $(a_i, a_j)$, com $a_i \le a_j$, vale $\abs{x - a_i} + \abs{x - a_j} \ge a_j - a_i$, com igualdade se e só se $x$ está entre os dois. A mediana está entre os dois pontos de *todos* os pares e, se $n$ é ímpar, coincide com o ponto do meio, que ficou sem par. Todos os termos são mínimos ao mesmo tempo.

A mesma prova dá o valor da soma: os maiores menos os menores. Com o vetor ordenado e somas de prefixo, o custo de juntar um intervalo $a[l..r)$ sai em $\bigO{1}$. Se a pessoa $i$ tem peso $w_i > 0$ (como $w_i$ pessoas no mesmo ponto), a resposta é a **mediana ponderada**: o primeiro ponto em que o peso acumulado chega à metade do total.

<a id="cod-mediana" class="ancora"></a>

```cpp title="Código 4.6 · Mediana, mediana ponderada e custo de juntar um intervalo"
--8<-- "04-paradigmas/mediana.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ em média (sem pesos), } \bigO{n \log n} \text{ (com pesos)}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: $a = (1, 2, 9, 10, 30)$"

    A mediana é $9$, com soma $8 + 7 + 0 + 1 + 21 = 37$, que é $(10 + 30) - (1 + 2)$. A média, $10{,}4$, é puxada pelo $30$ e custa mais: $39{,}2$.

**Reconhecendo a mediana disfarçada.**

-   **Igualar todos os valores**, somando ou subtraindo $1$ por operação: o alvo é a mediana (CSES *Stick Lengths*).

-   **Juntar as peças em posições consecutivas.** Se a $i$-ésima peça deve terminar em $x + i$, o custo $\abs{x + i - a_i}$ é $\abs{x - (a_i - i)}$: a resposta é a mediana dos valores $a_i - i$.

-   **Distância de Manhattan no plano.** A soma se separa em $x$ e $y$: use a mediana de cada coordenada.

!!! cuidado "Cuidado"

    -   A mediana minimiza a soma das distâncias. Para a soma dos *quadrados*, o melhor ponto é a média; para a *maior* distância, o ponto médio entre o menor e o maior valor.

    -   No plano com a distância euclidiana, a mediana de cada coordenada não serve: não há fórmula, e usa-se uma busca numérica ([Seção 3.7](../03-tecnicas-fundamentais/busca-ternaria.md)).

!!! dica "Dica"

    Antes de programar um guloso, tente refutá-lo com contraexemplos pequenos, ou compare-o com uma força bruta via *stress testing* ([Seção A.4](../a-ambiente-de-prova/stress.md)). Gulosos errados costumam falhar em casos com 3 ou 4 elementos. Os testes do [Código 4.5](#cod-gulosos) fazem exatamente isso, comparando com todas as escolhas possíveis.

<!-- apostila:fim -->

## Exemplos e detalhes

### Exemplo: quantas tarefas cabem no tempo

Steph tem $X$ minutos de férias para aprender algoritmos. São $N$ algoritmos, e cada um leva um certo tempo para aprender. Quantos algoritmos ela consegue aprender no, no máximo, dentro do tempo disponível?

$$ X = 15 $$

$$ tempos = {4, 3, 8, 4, 7, 3} $$

Você poderia tentar algumas estratégias para escolher os algoritmos a aprender:

- Na ordem que vieram: $4 + 3 + 8 = 15$ (3 algoritmos)
- Os mais demorados primeiro: $8 + 7 = 15$ (2 algoritmos)
- Os mais rápidos primeiro: $3 + 3 + 4 + 4 = 14$ (4 algoritmos)

A estratégia gulosa de escolher os algoritmos mais rápidos primeiro permite que Steph aprenda o maior número possível de algoritmos dentro do tempo disponível. Isso acontece porque cada algoritmo tem o mesmo "peso", ou seja, cada um conta como uma unidade de aprendizado, e escolher os mais rápidos primeiro maximiza o número total de algoritmos aprendidos.

```cpp
vll a(n);                           // tempo de cada algoritmo   
sort(a.begin(), a.end());           // a chave da ordenação
int usado = 0, cnt = 0;
for (int i = 0; i < n; i++) {
    if (usado + a[i] > X) break;    // não cabe: para
    usado += a[i];
    cnt++;
}
cout << cnt << endl;
```

### Escalonamento, estratégia por estratégia

Vão ocorrer $N$ eventos, cada um com início e fim. Você só assiste um evento por vez - e se for assitir, assiste **inteiro**. Trocar de sala é instantâneo. Qual o máximo de eventos que dá para assistir?

![Eventos representados como intervalos no tempo](../assets/imagens/agendamento-1.svg){ .diagrama }

Algumas estratégias possíveis são:

- Escolher o evento que começa antes primeiro

![Escolher primeiro o que começa antes falha](../assets/imagens/agendamento-2.svg){ .diagrama }

Resulta em *WA*.

- Escolher o evento mais curto primeiro

![Escolher primeiro o mais curto falha](../assets/imagens/agendamento-3.svg){ .diagrama }

Resulta em *WA* e é mais difícil de implementar.

- Escolher o evento que termina antes primeiro

![Escolher primeiro o que termina antes é ótimo](../assets/imagens/agendamento-4.svg){ .diagrama }

Resulta em *AC* e é a estratégia correta. A prova de que essa estratégia funciona é um pouco mais complexa, mas a ideia é que, ao escolher o evento que termina mais cedo, você deixa mais espaço para os próximos eventos, aumentando a chance de assistir a mais eventos no total.

```cpp
int n;                            // número de eventos
cin >> n;
vector<pair<int,int>> ev(n);      // {fim, inicio}
sort(ev.begin(), ev.end());       // o sort ordena pelo fim  
int fimAtual = -1, ans = 0;

for (int i = 0; i < n; i++) {
    int fim = ev[i].first, ini = ev[i].second;
    if (ini >= fimAtual) { fimAtual = fim; ans++; }  // cabe? pega
}
cout << ans << endl;;
```

### Quando o guloso falha: a mochila

Você tem uma mochila com capacidade $W$ e tem $N$ itens. Cada item tem um peso $w_i$ e um valor $v_i$. O objetivo é maximizar o valor total dos itens na mochila sem exceder a capacidade.

Por exemplo, $W = 4$, $N = 4$, e os itens são:

- Item 1: peso = 3, valor = 14
- Item 2: peso = 2, valor = 10
- Item 3: peso = 2, valor = 10
- Item 4: peso = 1, valor = 4

Algumas estratégias gulosas podem ser tentadas, como escolher os itens com maior valor primeiro ou os itens com menor peso primeiro. No entanto, essas estratégias não garantem uma solução ótima para o problema da mochila.

Novamente, uma abordagem de [Programação Dinâmica](../06-programacao-dinamica/fundamentos.md) é necessária para resolver o problema da mochila de forma ótima.

### Prova por AC

Muitas vezes, é extremamente difícil provar que uma estratégia gulosa leva a uma solução ótima. No entanto, se você conseguir implementar a estratégia e ela passar em todos os casos de teste, e possívelmente em outros casos de teste, você pode ter confiança de que a estratégia é correta.

Isso é conhecido como "prova por AC" (Accepted), onde a aceitação do código em todos os casos de teste serve como uma forma de validação da estratégia gulosa.

!!! cuidado "Aviso"
    Um WA pode custar caro na hora da prova, e como a prova por AC não é uma prova formal, é sempre bom tentar entender o porquê de uma estratégia gulosa funcionar ou não para um determinado problema.
