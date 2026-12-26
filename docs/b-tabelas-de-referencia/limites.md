# Limites de complexidade

<!-- apostila:inicio -->

Com cerca de $10^8$ operações simples por segundo, a tabela abaixo indica a complexidade esperada a partir do maior valor de $n$ nas restrições (para um limite de tempo da ordem de 1 segundo). A explicação está na [Seção 1.4](../01-introducao/lendo-problema.md) e na [Seção 3.1](../03-tecnicas-fundamentais/complexidade.md).

<a id="tab-limites" class="ancora"></a>**Tabela B.1.** Complexidade aceitável em função do tamanho da entrada.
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

-   Com vários casos de teste, use a *soma* dos tamanhos (quando o enunciado a limita) ou multiplique pelo número de casos.

-   Perto do limite, a constante importa: `map`, `set`, recursão profunda e operações `%` são mais lentos que laços simples sobre vetores.

-   Memória: 256 MB comportam cerca de $6 \cdot 10^7$ `int` ou $3 \cdot 10^7$ `long long`.

<!-- apostila:fim -->
