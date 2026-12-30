# Função Z

<!-- animacao:z antes:cod-z -->

<!-- apostila:inicio -->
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
