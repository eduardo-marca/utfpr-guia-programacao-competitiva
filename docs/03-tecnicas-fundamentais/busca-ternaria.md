# Busca ternária

<!-- apostila:inicio -->

Uma função $f$ é **unimodal** em $[\mathit{lo}, \mathit{hi}]$ se é estritamente crescente até um ponto máximo e estritamente decrescente depois dele. Para encontrar o máximo, escolhemos dois pontos $m_1 < m_2$ que dividem o intervalo em três partes:

-   se $f(m_1) < f(m_2)$, o máximo não pode estar em $[\mathit{lo}, m_1)$: se estivesse, $f$ já estaria decrescendo entre $m_1$ e $m_2$, e teríamos $f(m_1) > f(m_2)$. Descartamos esse terço;

-   caso contrário, pelo mesmo argumento, descartamos $(m_2, \mathit{hi}]$.

Cada passo mantém $2/3$ do intervalo, então são necessários $\bigO{\log n}$ passos (com base $3/2$). Em reais, fazemos um número fixo de iterações; em inteiros, paramos quando restam poucos candidatos e testamos todos.

<a id="cod-busca-ternaria" class="ancora"></a>

```cpp title="Código 3.10 · Busca ternária em reais e em inteiros"
--8<-- "03-tecnicas-fundamentais/busca-ternaria.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ avaliações de } f$

**Memória:** $\bigO{1}$

</div>

!!! cuidado "Cuidado"

    A busca ternária exige unimodalidade *estrita*. Se $f$ tem trechos constantes (platôs) fora do máximo, $f(m_1) = f(m_2)$ não diz de que lado está o máximo, e a busca pode descartar a parte errada.

!!! dica "Dica"

    Em inteiros, uma alternativa é a busca binária na “derivada”: o máximo é o primeiro $x$ com $f(x) > f(x+1)$, um predicado monótono para $f$ unimodal. Use `primeiro_verdadeiro` do [Código 3.9](busca-binaria.md#cod-busca-binaria) com `ok(x) = f(x) > f(x + 1)`.

<!-- apostila:fim -->
