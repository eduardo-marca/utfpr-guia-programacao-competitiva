---
title: "Product-Bounded Arithmetic Sequences"
description: "Editorial em português de Product-Bounded Arithmetic Sequences, do AtCoder Beginner Contest 480."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Product-Bounded Arithmetic Sequences

<!-- editorial:abc480/e -->

## Enunciado resumido

Conte as progressões aritméticas de inteiros positivos que têm pelo menos $3$ termos, razão positiva e produto dos termos no máximo $N$.

**Limites:** $1 \le N \le 10^{18}$. O enunciado garante que a resposta é no máximo $10^{18}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma progressão é descrita por três números: o tamanho, o primeiro termo e a razão. Que tamanho máximo ela pode ter?

??? dica "Dica 2"

    Se a progressão tem pelo menos $3$ termos crescentes, qual é o maior primeiro termo possível?

??? dica "Dica 3"

    Fixe o tamanho e o primeiro termo. O que acontece com o produto quando a razão aumenta?

## Solução

Uma progressão fica definida pelo tamanho $m \ge 3$, pelo primeiro termo $a \ge 1$ e pela razão $d \ge 1$. O produto é

$$
a (a + d)(a + 2d) \cdots (a + (m - 1) d)
$$

e cresce com cada um dos três. Vejamos quantos valores cada um pode ter.

**Observação 1: o tamanho é pequeno.** O menor produto com $m$ termos é $1 \cdot 2 \cdots m = m!$. Como $19! \le 10^{18} < 20!$, temos $m \le 19$.

**Observação 2: o primeiro termo não passa de $10^6$.** O produto de três ou mais termos, todos maiores ou iguais a $a$, é pelo menos $a^3$. Logo $a^3 < N$ e $a < 10^6$. Com $m = 4$, o limite já cai para cerca de $N^{1/4} \approx 3 \cdot 10^4$, e continua caindo para tamanhos maiores.

**Observação 3: a razão se conta em bloco.** A razão pode ser enorme: com $m = 3$ e $a = 1$, ela passa de $7 \cdot 10^8$. Mas o produto cresce com $d$. Se a razão $d$ serve, todas as menores também servem. Então, com $m$ e $a$ fixos, basta achar a *maior* razão $D$ que serve, por busca binária, e somar $D$ à resposta.

**Dois cortes.** Quando nem $d = 1$ serve para um certo $a$, nenhum $a$ maior serve, e passamos ao próximo tamanho. Além disso, a maior razão nunca aumenta quando $a$ aumenta, então ela pode ser o limite superior da próxima busca.

**Por que as ideias ingênuas falham.** Listar as progressões uma a uma é inviável: para $N = 10^{18}$ são mais de $10^{12}$, como mostra o segundo exemplo. Percorrer todos os pares $(a, d)$ tem o mesmo custo. O que torna o problema viável é não percorrer a razão.

**Calcular o produto sem estourar.** Multiplicamos termo a termo em `__int128` e paramos assim que o resultado passa de $N$. Antes de cada multiplicação, o produto é no máximo $10^{18}$, e cada termo é menor que $2 \cdot 10^{10}$. O resultado cabe com folga em $128$ bits, mas não em $64$.

!!! exemplo "Exemplo: as progressões com produto até 24"

    O enunciado cita que são $4$. A tabela mostra a maior razão em cada caso:

    | $m$ | $a$ | **Produtos** | **Maior razão** |
    |---|---|---|---|
    | 3 | 1 | $d = 2$: $1 \cdot 3 \cdot 5 = 15$; $d = 3$: $1 \cdot 4 \cdot 7 = 28$ | 2 |
    | 3 | 2 | $d = 1$: $2 \cdot 3 \cdot 4 = 24$; $d = 2$: $2 \cdot 4 \cdot 6 = 48$ | 1 |
    | 3 | 3 | $d = 1$: $3 \cdot 4 \cdot 5 = 60$ | 0 |
    | 4 | 1 | $d = 1$: $1 \cdot 2 \cdot 3 \cdot 4 = 24$; $d = 2$: $1 \cdot 3 \cdot 5 \cdot 7 = 105$ | 1 |
    | 4 | 2 | $d = 1$: $2 \cdot 3 \cdot 4 \cdot 5 = 120$ | 0 |

    Com $5$ termos, o menor produto é $5! = 120$, e paramos. O total é $2 + 1 + 1 = 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^{1/3} \log N}$

**Memória:** $\bigO{1}$

</div>

O tamanho $3$ domina: os outros têm muito menos primeiros termos.

## Código

```cpp title="Product-Bounded Arithmetic Sequences"
--8<-- "editoriais/abc480/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular o produto todo em `long long` e só depois comparar com $N$. O valor estoura e pode voltar a parecer pequeno.

    -   Começar a busca binária com um limite baixo para a razão, como $10^6$. Para $m = 3$ e $a = 1$, ela passa de $7 \cdot 10^8$.

    -   Usar raiz cúbica em ponto flutuante para limitar $a$. O teste com $d = 1$ dá o limite exato, sem arredondamento.

    -   Contar progressões com $2$ termos ou razão $0$.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md) (busca binária na resposta), [Seção 4.1](../../04-paradigmas/busca-completa.md) e [Seção 2.2](../../02-cpp-e-stl/tipos.md) (limites dos tipos e `__int128`).

**Testes:** os 2 exemplos oficiais, incluindo $N = 10^{18}$, e todos os $N$ até $5000$ contra a lista de todas as progressões. Sem envio ao juiz.
