---
title: "Least Elements"
description: "Editorial em português de Least Elements, do AtCoder Beginner Contest 281, problema E."
problema: https://atcoder.jp/contests/abc281/tasks/abc281_e
---

# Least Elements

<!-- editorial:problema -->

## Enunciado resumido

Dado um vetor com $N$ inteiros, olhe cada janela de $M$ elementos seguidos e imprima a soma dos $K$ menores dela.

**Limites:** $1 \le K \le M \le N \le 2 \cdot 10^5$ e $1 \le A_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Ordenar cada janela custa quanto no total?

??? dica "Dica 2"

    Divida a janela em dois grupos: os $K$ menores e o resto. O que muda quando entra um elemento? E quando sai?

??? dica "Dica 3"

    Quem precisa trocar de grupo é sempre o maior dos menores ou o menor do resto. Que estrutura entrega os dois rápido?

## Solução

**Por que ordenar cada janela falha.** Com $M = 10^5$, são $10^5$ ordenações de $10^5$ elementos.

**Dois grupos.** Mantenha os elementos da janela divididos em:

- **dentro:** os $K$ menores, com a soma deles sempre atualizada;
- **fora:** os outros.

<figure class="figura" markdown="span">
![Janela 3, 1, 4, 1 com K igual a 3. O grupo dentro tem 1, 1 e 3, com soma 5; o grupo fora tem 4.](../../assets/figuras/editoriais/problemas/abc281-e.svg){ .diagrama }
</figure>

**Entra $x$.** Coloque em *dentro*. Se passou de $K$ elementos, mande o maior de *dentro* para *fora*. Isso funciona mesmo quando $x$ é grande: ele próprio é o que sai.

**Sai $x$.** Se ele está em *dentro*, tire e, se *fora* não está vazio, traga o menor de lá para a vaga. Senão, tire de *fora*, e a soma não muda.

Cada troca mexe em um elemento só. A soma é corrigida na hora, sem percorrer o grupo.

**A estrutura.** É preciso achar o menor, o maior e um valor qualquer, com repetição. O `multiset` faz tudo em tempo $\log M$.

**Por que os grupos ficam certos.** Depois de cada operação, todo elemento de *dentro* é menor ou igual a todo elemento de *fora*, e *dentro* tem $K$ elementos sempre que há pelo menos $K$ na janela.

!!! exemplo "Exemplo: 3, 1, 4, 1, 5, 9 com $M = 4$ e $K = 3$"

    | Passo | Dentro | Fora | Soma |
    |---|---|---|---:|
    | primeira janela | 1, 1, 3 | 4 | **5** |
    | sai 3 | 1, 1, 4 | | 6 |
    | entra 5 | 1, 1, 4 | 5 | **6** |
    | sai 1 | 1, 4, 5 | | 10 |
    | entra 9 | 1, 4, 5 | 9 | **10** |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log M}$

**Memória:** $\bigO{M}$

</div>

## Código

```cpp title="Least Elements"
--8<-- "editoriais/problemas/abc281-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Apagar com `dentro.erase(x)`, que remove **todas** as cópias de $x$. Passe o iterador de uma só.

    -   Descontar $x$ da soma quando ele estava em *fora*.

    -   Guardar a soma em `int`. Ela pode chegar a $2 \cdot 10^{14}$.

**No guia:** [Seção 3.5](../../03-tecnicas-fundamentais/janela.md) (janela deslizante) e [Seção 2.5](../../02-cpp-e-stl/associativos.md) (`multiset`).

**Testes:** os 2 casos oficiais, 600 vetores aleatórios contra a ordenação de cada janela e quatro casos com $N = 2 \cdot 10^5$ (0,17 s). Sem envio ao juiz.
