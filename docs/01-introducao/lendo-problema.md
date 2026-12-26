# Lendo e analisando um problema

<!-- apostila:inicio -->

Um enunciado costuma ter as seguintes partes:

1.  **História**: um contexto que disfarça o problema real. O primeiro trabalho é retirá-lo e reescrever o problema em termos matemáticos (“dado um vetor de $n$ inteiros, encontre…”).

2.  **Entrada**: o formato exato dos dados e os seus **limites** (as *restrições*), como $1 \le n \le 2 \cdot 10^5$ e $\abs{a_i} \le 10^9$.

3.  **Saída**: o que imprimir, com formatação.

4.  **Exemplos**: entradas e saídas de exemplo, às vezes com uma explicação. Simule-os à mão: é a melhor forma de confirmar que você entendeu o problema.

5.  **Limites de tempo e de memória**: tipicamente 1 a 3 segundos e algumas centenas de megabytes.

**As restrições dizem qual é o algoritmo.** Um computador atual executa em torno de $10^8$ operações simples por segundo. Comparando os limites da entrada com o limite de tempo, dá para estimar a complexidade máxima aceitável *antes* de pensar na solução, o que reduz muito o espaço de busca. A [Tabela 1.1](#tab-limites-introducao) resume essa relação; a análise de complexidade é explicada em detalhes no [Capítulo 3](../03-tecnicas-fundamentais/index.md).

<a id="tab-limites-introducao" class="ancora"></a>**Tabela 1.1.** Complexidade aceitável em função do tamanho da entrada (limite de tempo da ordem de 1 segundo).
{ .legenda }

| **Tamanho de $n$** | **Complexidade** | **Técnicas típicas** |
|---|---|---|
| $n \le 10$–$11$ | $\bigO{n!}$, $\bigO{n! \cdot n}$ | permutações, busca completa |
| $n \le 20$–$25$ | $\bigO{2^n}$, $\bigO{2^n \cdot n}$ | subconjuntos, DP com máscara |
| $n \le 40$ | $\bigO{2^{n/2} \cdot n}$ | meet in the middle |
| $n \le 100$–$500$ | $\bigO{n^3}$ | Floyd-Warshall, DP em intervalos |
| $n \le 2000$–$5000$ | $\bigO{n^2}$ | DP quadrática, todos os pares |
| $n \le 10^5$ | $\bigO{n \sqrt n}$ | decomposição em raiz, Mo |
| $n \le 10^5$–$10^6$ | $\bigO{n \log n}$, $\bigO{n \log^2 n}$ | ordenação, busca binária, árvores |
| $n \le 10^7$–$10^8$ | $\bigO{n}$ | varredura, dois ponteiros, crivo |
| $n$ até $10^{18}$ | $\bigO{\log n}$, $\bigO{\sqrt n}$, $\bigO{1}$ | fórmula, busca binária, exponenciação |

!!! exemplo "Exemplo: usando as restrições"

    Um problema pede o número de pares $i < j$ com $a_i + a_j = k$.

    -   Se $n \le 1000$, testar todos os pares, $\bigO{n^2} \approx 10^6$ operações, é suficiente.

    -   Se $n \le 2 \cdot 10^5$, testar todos os pares faria $2 \cdot 10^{10}$ operações: **TLE**. É preciso algo em $\bigO{n \log n}$, como ordenar e usar busca binária ou dois ponteiros ([Capítulo 3](../03-tecnicas-fundamentais/index.md)).

Os limites também indicam o **tipo** das variáveis: se os valores chegam a $10^9$ e é preciso somar vários, o resultado não cabe em `int` (máximo $\approx 2{,}1 \cdot 10^9$) e exige `long long` ([Seção 2.2](../02-cpp-e-stl/tipos.md)).

!!! dica "Dica"

    Antes de programar, responda: (1) qual é o problema, sem a história? (2) qual complexidade os limites permitem? (3) a minha ideia funciona nos exemplos e em casos extremos (mínimo, máximo, todos iguais)? Escrever a ideia no papel antes de usar o computador economiza o recurso mais disputado do time.

<!-- apostila:fim -->
