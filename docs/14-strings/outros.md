# Rotação mínima e fatoração de Lyndon

<!-- apostila:inicio -->

**Problema.** Entre todas as rotações de $s$ (as strings $s[i..n) + s[0..i)$), encontrar a menor em ordem lexicográfica (Minimal Rotation, CSES). Isso dá uma forma canônica para strings *circulares*: duas strings são rotações uma da outra se e só se têm a mesma rotação mínima. Comparar as $n$ rotações custa $\bigO{n^2}$.

**Rotação mínima em $\bigO{n}$.** Mantenha duas candidatas $i < j$ e compare as rotações que começam nelas, letra a letra. Se a primeira diferença está no deslocamento $k$ e, digamos, $s[i + k] > s[j + k]$, nenhuma rotação que começa em $i, i + 1, \ldots, i + k$ pode ser a menor: a que começa em $i + t$ perde para a que começa em $j + t$, que tem o mesmo prefixo de $k - t$ letras e é menor na seguinte. Então $i$ salta para $i + k + 1$. Cada comparação descarta posições ou avança $k$, e cada candidata anda no máximo $n$, logo o total é $\bigO{n}$.

!!! definicao "Definição 14.10"

    Uma **palavra de Lyndon** é uma string não vazia estritamente menor que todas as suas rotações próprias (equivalentemente, menor que todos os seus sufixos próprios). Exemplos: `a`, `ab`, `aab`, `abb`; `aa` e `ba` não são.

!!! teorema "Teorema 14.11 (Chen-Fox-Lyndon)"

    Toda string se escreve de forma única como $w_1 w_2 \cdots w_k$, com cada $w_i$ uma palavra de Lyndon e $w_1 \ge w_2 \ge \cdots \ge w_k$.

**Algoritmo de Duval.** A fatoração é calculada da esquerda para a direita em $\bigO{n}$. A partir de $i$, o trecho $s[i..j)$ lido até agora tem a forma $w^p w'$, com $w$ de Lyndon e $w'$ prefixo de $w$; $k$ aponta a letra de $w$ que deveria vir a seguir. Ao ler $s_j$:

-   se $s_j = s_k$, o padrão continua ($k$ avança);

-   se $s_j > s_k$, o trecho inteiro vira uma única palavra de Lyndon (maior), e $k$ volta para $i$;

-   se $s_j < s_k$ (ou a string acabou), as $p$ cópias de $w$ são fatores definitivos; recomeçamos depois delas.

<a id="cod-lyndon" class="ancora"></a>

```cpp title="Código 14.12 · Fatoração de Lyndon (Duval) e rotação mínima"
--8<-- "14-strings/lyndon.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

!!! nota "Observação"

    As duas técnicas se ligam: a rotação mínima de $s$ começa no início do último fator de Lyndon de $ss$ que começa antes da posição $n$. O código usa a versão com duas candidatas, mais curta.

<!-- apostila:fim -->
