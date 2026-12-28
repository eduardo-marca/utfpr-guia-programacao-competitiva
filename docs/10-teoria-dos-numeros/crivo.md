# Crivo de Eratóstenes

<!-- animacao:crivo antes:"## Crivo linear" -->

<!-- apostila:inicio -->

**Problema.** Quais números até $n = 10^7$ são primos? Testar cada um por divisão até a raiz custa $\bigO{n \sqrt n}$.

!!! ideia "Ideia principal"

    Em vez de testar cada número, risque os múltiplos de cada primo: o que sobrar sem riscar é primo.

O **crivo de Eratóstenes** percorre $i = 2, 3, \ldots$; se $i$ ainda não foi riscado, é primo, e riscamos $i^2, i^2 + i, i^2 + 2i, \ldots$ (os múltiplos menores que $i^2$ já foram riscados por primos menores). Basta ir até $i \le \sqrt n$. O custo é $\sum_{p \le n} n/p = \bigO{n \log \log n}$, praticamente linear.

<figure class="figura" markdown="span" id="fig-crivo">
![Crivo até 50. Os destacados são primos; nos compostos, o número pequeno é o primo que os riscou primeiro. Como 7 ≤ √50 < 11, bastam os primos 2, 3, 5 e 7.](../assets/figuras/10-teoria-dos-numeros/crivo.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 10.1.</strong> Crivo até 50. Os destacados são primos; nos compostos, o número pequeno é o primo que os riscou primeiro. Como $7 \le \sqrt{50} < 11$, bastam os primos 2, 3, 5 e 7.</figcaption>
</figure>

## Crivo linear e menor fator primo

O **crivo linear** calcula, para cada $i \le n$, o **menor fator primo** $\mathit{spf}[i]$, marcando cada composto exatamente uma vez. Para cada $i$ e cada primo $p \le \mathit{spf}[i]$, o número $i \cdot p$ tem menor fator primo $p$. Todo composto $x$ é gerado uma única vez, como $x = (x / \mathit{spf}[x]) \cdot \mathit{spf}[x]$, então o custo é $\bigO{n}$. Com $\mathit{spf}$, qualquer $x \le n$ é fatorado dividindo repetidamente por $\mathit{spf}[x]$, em $\bigO{\log x}$ ([Seção 10.5](fatoracao.md)).

<a id="cod-crivo" class="ancora"></a>

```cpp title="Código 10.5 · Crivo de Eratóstenes e crivo linear"
--8<-- "10-teoria-dos-numeros/crivo.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log \log n} \text{ e } \bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Crivo segmentado

Para os primos num intervalo $[L, R]$ com $R$ até $10^{12}$, mas $R - L$ pequeno (até $10^7$), não é possível crivar até $R$. Todo composto $x \le R$ tem um fator primo $\le \sqrt R \le 10^6$. Então crivamos até $\sqrt R$ e, para cada primo $p$ encontrado, riscamos os múltiplos de $p$ dentro de $[L, R]$, começando no primeiro múltiplo $\ge \max(L, p^2)$.

<a id="cod-crivo-segmentado" class="ancora"></a>

```cpp title="Código 10.6 · Crivo segmentado"
--8<-- "10-teoria-dos-numeros/crivo-segmentado.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(R - L) \log \log R + \sqrt R}$

**Memória:** $\bigO{R - L + \sqrt R}$

</div>

!!! dica "Dica"

    -   Há $78\,498$ primos até $10^6$ e $664\,579$ até $10^7$; em geral, cerca de $n / \ln n$. O maior intervalo entre primos consecutivos até $10^9$ é menor que 300.

    -   `vector<bool>` guarda um bit por posição: um crivo até $10^8$ usa $12{,}5$ MB. Para $10^7$, `vector<int> spf` usa 40 MB; confira o limite de memória.

<!-- apostila:fim -->
