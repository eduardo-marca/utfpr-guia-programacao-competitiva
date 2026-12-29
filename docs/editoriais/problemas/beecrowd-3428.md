---
title: "Estourando Balões"
description: "Editorial em português de Estourando Balões, da primeira fase da Maratona SBC de 2022."
problema: https://judge.beecrowd.com/pt/problems/view/3428
---

# Estourando Balões

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ balões em um plano, um em cada posição da esquerda para a direita, e o balão $i$ está na altura $H_i$. Uma flecha parte da esquerda, em qualquer altura, e voa para a direita. Ao acertar um balão, ela o estoura e desce uma unidade. Ache o menor número de flechas que estoura todos os balões.

**Limites:** $1 \le N \le 5 \cdot 10^5$ e $1 \le H_i \le 10^6$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Percorra os balões da esquerda para a direita. O primeiro precisa de uma flecha. E o segundo, em que caso não precisa de uma nova?

??? dica "Dica 2"

    Se uma flecha já está voando na altura do próximo balão, vale a pena não usá-la?

??? dica "Dica 3"

    Você não precisa saber qual flecha é qual. Basta saber quantas estão em cada altura.

## Solução

**Simular da esquerda para a direita.** Todas as flechas passam pelas posições na mesma ordem. Ao chegar ao balão $i$, na altura $h$, há duas situações:

- existe uma flecha voando na altura $h$. Ela estoura o balão e passa para $h - 1$;
- não existe. É preciso atirar uma nova na altura $h$, que também fica em $h - 1$.

Note que não há escolha. Uma flecha na altura $h$ **vai** bater no balão. E as flechas de outras alturas não podem ajudar.

**Por que é mínimo.** Uma flecha nova só é atirada quando não há outra saída. Atirar uma flecha a mais antes, já pensando neste balão, custaria o mesmo que atirá-la agora. Se várias flechas estão em $h$, tanto faz qual delas consideramos: elas são iguais dali em diante, e contamos uma só. Atirar duas juntas nunca ajuda, porque a segunda pode ser atirada só quando fizer falta.

**Por que não procurar uma a uma.** Guardar a lista de flechas e procurar uma na altura certa custa até $N$ por balão, ou $2{,}5 \cdot 10^{11}$ no total. Em vez disso, use um vetor: `flechas[h]` é o número de flechas na altura $h$. Cada balão só altera duas posições.

!!! exemplo "Exemplo: alturas 5 3 2 4 6 1"

    <figure class="figura" markdown="span">
    ![Seis balões, nas alturas 5, 3, 2, 4, 6 e 1. A primeira flecha acerta o de altura 5 e o de altura 4. A segunda acerta 3, 2 e 1. A terceira acerta só o de altura 6.](../../assets/figuras/editoriais/problemas/beecrowd-3428.svg){ .diagrama }
    </figure>

    | Balão | Há flecha nessa altura? | Total |
    |---|---|---|
    | 5 | não, atira a primeira | 1 |
    | 3 | não, atira a segunda | 2 |
    | 2 | sim, a segunda | 2 |
    | 4 | sim, a primeira | 2 |
    | 6 | não, atira a terceira | 3 |
    | 1 | sim, a segunda | 3 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + H}$

**Memória:** $\bigO{H}$

</div>

$H = 10^6$ é a maior altura. Com um `map` no lugar do vetor, o custo seria $\bigO{N \log N}$.

## Código

```cpp title="Estourando Balões"
--8<-- "editoriais/problemas/beecrowd-3428.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar só as descidas de um balão para o seguinte. A flecha pode pular vários balões entre dois acertos.

    -   Ordenar os balões por altura. A ordem das posições decide quais uma flecha alcança.

    -   Procurar a maior subsequência em que as alturas caem de um em um e removê-la. É caro e não é necessário.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos) e [Seção 2.5](../../02-cpp-e-stl/associativos.md) (`map` para contagens).

**Testes:** os 4 exemplos oficiais, 400 casos aleatórios com até 8 balões contra todas as sequências de tiros e um caso com $N = 5 \cdot 10^5$. Sem envio ao juiz.
