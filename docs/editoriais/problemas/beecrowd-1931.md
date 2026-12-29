---
title: "Mania de Par"
description: "Editorial em português de Mania de Par, da primeira fase da Maratona SBC de 2015."
problema: https://judge.beecrowd.com/pt/problems/view/1931
---

# Mania de Par

<!-- editorial:problema -->

## Enunciado resumido

Um país tem $C$ cidades e $V$ estradas de mão dupla, cada uma com um pedágio de valor $G$. Patrícia quer ir da cidade $1$ à cidade $C$ pagando o menor total, mas só aceita pagar uma **quantidade par** de pedágios. Ela pode repetir cidades e estradas. Imprima o menor total ou $-1$ se for impossível.

**Limites:** $2 \le C \le 10^4$, $0 \le V \le 50\,000$ e $1 \le G \le 10^4$. No beecrowd, a entrada tem vários casos de teste. Tempo de 1 segundo e memória de 200 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O caminho mais barato pode ter uma quantidade ímpar de estradas. Saber só a distância até cada cidade é suficiente?

??? dica "Dica 2"

    Ao chegar numa cidade, o que você precisa lembrar sobre o caminho feito? Quantos valores isso pode ter?

??? dica "Dica 3"

    Trate "cidade $u$ com quantidade par" e "cidade $u$ com quantidade ímpar" como dois lugares diferentes. Para onde cada estrada leva?

## Solução

**Por que o Dijkstra comum falha.** Ele guarda só o menor custo até cada cidade. Um caminho mais caro, mas com a outra paridade, seria jogado fora, e pode ser justamente o começo da resposta.

**Lembrar a paridade.** O que importa do passado é a cidade atual e se a quantidade de pedágios pagos até ali é par ou ímpar. Esse par de informações é um **estado**. Montamos um grafo novo, com dois vértices para cada cidade:

- $(u, 0)$: em $u$, com quantidade par;
- $(u, 1)$: em $u$, com quantidade ímpar.

Cada estrada entre $a$ e $b$ sempre troca a paridade: de $(a, 0)$ para $(b, 1)$ e de $(a, 1)$ para $(b, 0)$, e o mesmo de $b$ para $a$. Ela custa $G$ em todos os casos.

Um caminho com quantidade par de pedágios no mapa é um caminho de $(1, 0)$ até $(C, 0)$ no grafo novo, com o mesmo custo. Como os pesos são positivos, o Dijkstra resolve. O grafo só dobra de tamanho.

!!! exemplo "Exemplo: primeiro exemplo da prova"

    <figure class="figura" markdown="span">
    ![Duas fileiras com as cidades 1 a 4, a de cima para quantidade par e a de baixo para ímpar. Em traço grosso, o caminho de 1 par para 2 ímpar, com custo 2, e para 4 par, com custo 10. Em traço fino, de 2 ímpar para 3 par, com custo 1, e para 4 ímpar, com custo 6. As distâncias são 0, 2, 3, 12 no par da cidade 4 e 9 no ímpar.](../../assets/figuras/editoriais/problemas/beecrowd-1931.svg){ .diagrama }
    </figure>

    A figura mostra só os estados alcançados pelos caminhos mais baratos. O menor custo até a cidade $4$ é $9$, por $1, 2, 3, 4$, mas são três pedágios. Com quantidade par, o melhor é $1, 2, 4$, que custa $2 + 10 = 12$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(C + V) \log C}$

**Memória:** $\bigO{C + V}$

</div>

O custo é por caso de teste.

## Código

```cpp title="Mania de Par"
--8<-- "editoriais/problemas/beecrowd-1931.cpp"
```

!!! cuidado "Erros comuns"

    -   Rodar o Dijkstra comum e conferir a paridade no fim.

    -   Supor que o caminho não repete cidades. Dar a volta em um ciclo ímpar pode ser a única forma de acertar a paridade.

    -   Ler um caso só. No beecrowd, a entrada continua até o fim do arquivo: use `while (cin >> c >> v)`.

    -   Não limpar o grafo e as distâncias entre os casos.

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md) (caminhos mínimos).

**Testes:** os 2 exemplos oficiais e 900 grafos aleatórios com até 7 cidades, três por entrada, contra uma DP pelo número de pedágios, além de um caso com os limites máximos. Sem envio ao juiz.
