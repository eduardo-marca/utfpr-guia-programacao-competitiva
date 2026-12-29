---
title: "Union of Interval"
description: "Editorial em português de Union of Interval, do AtCoder Beginner Contest 256, problema D."
problema: https://atcoder.jp/contests/abc256/tasks/abc256_d
---

# Union of Interval

<!-- editorial:problema -->

## Enunciado resumido

São dados $N$ intervalos $[L_i, R_i)$, que incluem $L_i$ e **não** incluem $R_i$. Escreva a união deles com a menor quantidade possível de intervalos do mesmo tipo, em ordem crescente.

**Limites:** $1 \le N \le 2 \cdot 10^5$ e $1 \le L_i < R_i \le 2 \cdot 10^5$, tudo inteiro. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Desenhe os intervalos em uma reta. Em que ordem fica fácil juntá-los?

??? dica "Dica 2"

    Ordene pelo começo e monte um bloco por vez. Quando o próximo intervalo faz parte do bloco atual?

??? dica "Dica 3"

    Se o próximo intervalo faz parte do bloco, qual é o novo fim? Cuidado com um intervalo que está todo dentro do bloco.

## Solução

**Por que comparar todos os pares falha.** São cerca de $2 \cdot 10^{10}$ pares. E juntar dois intervalos pode criar um maior, que passa a encostar em outros já comparados.

**Ordenar pelo começo.** Com os intervalos nessa ordem, percorremos a lista montando um **bloco** $[\text{ini}, \text{fim})$. Para o próximo intervalo $[l, r)$, há dois casos:

- $l \le \text{fim}$: ele encosta no bloco ou começa dentro dele. O bloco passa a ir até $\max(\text{fim}, r)$;
- $l > \text{fim}$: há um **buraco** entre $\text{fim}$ e $l$. O bloco está pronto. Imprimimos e começamos outro com $[l, r)$.

No fim, falta imprimir o último bloco.

**Por que o bloco pode ser fechado.** Todos os intervalos seguintes começam em $l$ ou depois. Nenhum deles pode cobrir o buraco. Por isso, dois blocos vizinhos nunca podem virar um só, e a quantidade é a menor possível.

**Encostar também conta.** $[10, 20)$ e $[20, 30)$ se juntam em $[10, 30)$: o primeiro não inclui o $20$, mas o segundo inclui, e não sobra buraco. Por isso a comparação é `l <= fim`, com o igual.

!!! exemplo "Exemplo: cinco intervalos"

    Já em ordem, os intervalos são $[1,4)$, $[2,6)$, $[3,5)$, $[6,8)$ e $[10,12)$.

    <figure class="figura" markdown="span">
    ![Cinco intervalos em uma reta. Os quatro primeiros formam o bloco de 1 a 8. Depois de um buraco de 8 a 10, vem o bloco de 10 a 12.](../../assets/figuras/editoriais/problemas/abc256-d.svg){ .diagrama }
    </figure>

    | Próximo | Bloco antes | O que acontece |
    |---|---|---|
    | $[2,6)$ | $[1,4)$ | $2 \le 4$: vira $[1,6)$ |
    | $[3,5)$ | $[1,6)$ | $3 \le 6$, e o fim continua $6$ |
    | $[6,8)$ | $[1,6)$ | encosta: vira $[1,8)$ |
    | $[10,12)$ | $[1,8)$ | $10 > 8$: imprime $1\ 8$ e começa outro |

    No fim, imprime $10\ 12$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

Como as coordenadas vão só até $2 \cdot 10^5$, também dá para marcar com um vetor de diferenças quais trechos $[x, x+1)$ estão cobertos e ler os blocos da esquerda para a direita. A solução por ordenação funciona com coordenadas de qualquer tamanho.

## Código

```cpp title="Union of Interval"
--8<-- "editoriais/problemas/abc256-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Fazer `fim = r` em vez de guardar o máximo. Um intervalo que está dentro do bloco encolheria o bloco.

    -   Usar `l < fim`. Intervalos que só encostam ficariam separados.

    -   Esquecer de imprimir o último bloco.

    -   Ordenar pelo fim, como no problema de escolher o maior número de intervalos separados. Aqui a ordem certa é pelo começo.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação) e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) (vetor de diferenças).

**Testes:** os 2 casos oficiais, o exemplo acima, 600 casos aleatórios contra a marcação de cada trecho da reta e um caso com $N = 2 \cdot 10^5$ (0,03 s). Sem envio ao juiz.
