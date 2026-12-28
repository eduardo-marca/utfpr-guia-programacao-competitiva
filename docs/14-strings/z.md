# Função Z

<!-- animacao:z antes:cod-z -->

<!-- apostila:inicio -->

!!! definicao "Definição 14.4 (Função Z)"

    Para $i > 0$, $z[i]$ é o tamanho do maior prefixo comum entre $s$ e o sufixo $s[i..]$. Por convenção, $z[0] = 0$.

Para $s = \texttt{aabxaab}$, $z = [0, 1, 0, 0, 3, 1, 0]$: o sufixo `aab` (posição 4) coincide com os 3 primeiros caracteres de $s$.

!!! ideia "Ideia principal"

    Mantenha o intervalo $[l, r)$ mais à direita já encontrado com $s[l..r) = s[0..r-l)$ (uma *Z-box*). Se $i < r$, o trecho $s[i..r)$ é uma cópia de $s[i-l..r-l)$, cujo valor $z[i-l]$ já é conhecido: começamos de $\min(r - i, z[i - l])$ em vez de 0.

Depois desse valor inicial, comparamos caractere a caractere. Cada comparação bem-sucedida além de $r$ aumenta $r$, que só cresce até $n$; então o total é $\bigO{n}$.

<a id="cod-z" class="ancora"></a>

```cpp title="Código 14.5 · Função Z e busca de padrão"
--8<-- "14-strings/z.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

**Busca de padrão.** Calcule a função Z de $p + \texttt{#} + t$, com um separador que não aparece em nenhuma das duas: as posições do texto com $z \ge |p|$ são ocorrências (o separador impede que $z$ ultrapasse $|p|$).

**Função Z ou função de prefixo?** As duas resolvem os mesmos problemas e podem ser convertidas uma na outra em $\bigO{n}$. A função Z é mais direta quando o problema fala em “prefixo comum com $s$ a partir de $i$”; a de prefixo, quando fala em bordas, períodos ou em processar o texto caractere a caractere (o autômato). Use a que achar mais natural.

!!! exemplo "Exemplo: Prefixes and Suffixes, Codeforces 432D"

    Para cada prefixo de $s$ que também é sufixo, conte quantas vezes ele ocorre em $s$. Os tamanhos dos prefixos que são sufixos são os $L$ com $z[n - L] = L$ (e o próprio $n$). Um prefixo de tamanho $L$ ocorre na posição $i$ se $z[i] \ge L$; com um vetor de contagem dos valores de $z$ e somas de sufixos ([Seção 3.3](../03-tecnicas-fundamentais/prefixos.md)), cada resposta sai em $\bigO{1}$.

<!-- apostila:fim -->

## Exemplos e detalhes

### Buscar um padrão, passo a passo

Procure `aba` em `abababa`. A string `aba#abababa` tem esta função Z:

| Posição | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Letra | a | b | a | # | a | b | a | b | a | b | a |
| `z` | 0 | 0 | 1 | 0 | 3 | 0 | 3 | 0 | 3 | 0 | 1 |

Há três valores iguais a 3, nas posições 4, 6 e 8. Tirando o padrão e o separador, que ocupam 4 posições, as ocorrências começam em 0, 2 e 4 do texto. Elas se sobrepõem, e todas são encontradas.

### Problema: menor período

Qual é o menor $p$ tal que $s[i] = s[i + p]$ sempre que as duas posições existem? Deslocar $s$ em $p$ precisa casar até o fim, isto é, $p + z[p] = n$:

```cpp title="Menor período com a função Z"
int menor_periodo(const string& s) {
    vi z = funcao_z(s);
    for (int p = 1; p < sz(s); p++)
        if (p + z[p] == sz(s)) return p;
    return sz(s);
}
```

Em `abcabcab`, $z[3] = 5$ e $3 + 5 = 8$: o período é 3. Para que $s$ seja uma repetição **exata** de um bloco, o período também precisa dividir $n$. Aqui, 3 não divide 8.

### Erros comuns

#### Usar um separador que aparece no texto

Se `#` pode aparecer na entrada, escolha outro caractere. Sem separador, `z` pode passar de $|p|$, e aí a comparação tem que ser $\ge |p|$, e não igualdade.

#### Esquecer o `min` com `r - i`

A cópia do começo só é garantida até o fim da caixa. Depois dela, é preciso comparar letra por letra.

#### Usar `z[0]`

Por convenção, `z[0] = 0`. Se a conta precisa do tamanho da string inteira, trate essa posição à parte.
