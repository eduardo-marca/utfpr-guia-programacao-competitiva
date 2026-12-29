---
title: "Meteors"
description: "Editorial em português de Meteors, do SPOJ."
problema: https://www.spoj.com/problems/METEORS/
---

# Meteors

<!-- editorial:problema -->

## Enunciado resumido

A órbita de um planeta é um círculo com $m$ setores, e cada setor pertence a um de $n$ países. São previstas $k$ chuvas de meteoros, em ordem. A chuva $(l, r, a)$ dá $a$ amostras a cada setor de $l$ até $r$, dando a volta se $l > r$. O país $i$ quer juntar $p_i$ amostras. Para cada país, diga depois de qual chuva ele atinge a meta, ou `NIE` se nunca atinge.

**Limites:** $1 \le n, m, k \le 300\,000$, e $1 \le p_i, a_i \le 10^9$. Tempo de 0,1 a 1,5 segundo, conforme o teste, e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para **um** país, a quantidade de amostras só cresce com o tempo. Como achar a primeira chuva que basta?

??? dica "Dica 2"

    Uma busca binária por país simula todas as chuvas de novo a cada teste. O que os países poderiam dividir?

??? dica "Dica 3"

    Em uma única passada pelas chuvas, cada país pode fazer um teste, no momento que lhe interessa. Quantas passadas são necessárias?

## Solução

**Por que as ideias diretas falham.** Atualizar cada setor em cada chuva dá até $9 \cdot 10^{10}$ passos. Uma busca binária para cada país também não serve: cada teste simula até $k$ chuvas, e são $n$ países.

**Um país só.** Depois de cada chuva, o total do país não diminui. Então a pergunta "as $c$ primeiras chuvas bastam?" tem respostas "não, ..., não, sim, ..., sim", e a busca binária acha o primeiro "sim".

**Todos ao mesmo tempo.** O caro é simular as chuvas, e a simulação é **a mesma** para todos os países. Fazemos então a busca binária em rodadas. Em cada rodada:

1. cada país com a resposta ainda indefinida calcula o meio do seu intervalo e entra na lista daquela chuva;
2. simulamos as chuvas da primeira à última, uma vez só;
3. depois da chuva $c$, os países da lista de $c$ somam seus setores e decidem se vão para a metade de cima ou de baixo.

Cada rodada corta os intervalos pela metade, então bastam cerca de $19$. Isso é a busca binária paralela.

**Simular as chuvas.** Precisamos somar $a$ em um trecho e ler o valor de um setor. Uma árvore de Fenwick sobre as diferenças faz as duas coisas em $\bigO{\log m}$: somamos $+a$ em $l$ e $-a$ em $r + 1$, e o valor do setor $s$ é a soma até $s$.

Em cada rodada, cada setor é lido no máximo uma vez, porque tem um dono só.

!!! exemplo "Exemplo: o caso oficial"

    <figure class="figura" markdown="span">
    ![Cinco setores dos países 1, 3, 2, 1 e 3. A chuva 1 dá 4 amostras aos setores 4, 5, 1 e 2; a chuva 2 dá 1 aos setores 1 a 3; a chuva 3 dá 2 aos setores 3 a 5.](../../assets/figuras/editoriais/problemas/spoj-meteors.svg){ .diagrama }
    </figure>

    As metas são $10$, $5$ e $7$. A resposta de cada país está em $(\text{baixo}, \text{alto}]$, e $\text{alto} = 4$ significa `NIE`.

    | Rodada | País | Testa a chuva | Total | Meta | Novo intervalo |
    |---|---|---|---|---|---|
    | 1 | 1 | 2 | 9 | 10 | $(2, 4]$ |
    | 1 | 2 | 2 | 1 | 5 | $(2, 4]$ |
    | 1 | 3 | 2 | 9 | 7 | $(0, 2]$ |
    | 2 | 1 | 3 | 11 | 10 | $(2, 3]$ |
    | 2 | 2 | 3 | 3 | 5 | $(3, 4]$ |
    | 2 | 3 | 1 | 8 | 7 | $(0, 1]$ |

    As respostas são $3$, `NIE` e $1$.

**Caber no tempo.** O limite é apertado, e a versão direta levou quase o dobro do tempo nos nossos testes. O código faz três economias:

- uma chuva que dá a volta soma em **todos** os setores, com uma variável, e desconta do trecho que ficou de fora;
- na Fenwick, os caminhos de $l$ e de $r + 1$ se encontram, e dali em diante $+a$ e $-a$ se cancelam. Paramos no encontro;
- os setores de cada país ficam lado a lado em um único vetor.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(k + m + n) \log k \log m}$

**Memória:** $\bigO{n + m + k}$

</div>

## Código

```cpp title="Meteors"
--8<-- "editoriais/problemas/spoj-meteors.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar os setores de um país até o fim. O total pode passar de $9 \cdot 10^{18}$. Pare quando atingir a meta.

    -   Esquecer de zerar a Fenwick no começo de cada rodada.

    -   Não separar "a última chuva basta" de "nenhuma basta". O código usa $k + 1$ para `NIE`.

    -   Tratar $l > r$ como erro de entrada. É uma chuva que dá a volta.

**No guia:** [Seção 16.2](../../16-topicos-adicionais/offline.md#busca-binária-paralela) (busca binária paralela) e [Seção 5.4](../../05-estruturas-de-dados/fenwick.md) (árvore de Fenwick).

**Testes:** o caso oficial, 500 casos aleatórios com até 6 países, setores e chuvas contra uma simulação direta e três casos com $n$, $m$ ou $k$ iguais a $300\,000$ (até 1,1 s). O processador do SPOJ é diferente do nosso, então não dá para garantir que o código passa no limite de tempo. Sem envio ao juiz.
