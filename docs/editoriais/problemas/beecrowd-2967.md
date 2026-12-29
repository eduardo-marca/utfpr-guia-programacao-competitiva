---
title: "Florestas em Risco"
description: "Editorial em português de Florestas em Risco, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2967
---

# Florestas em Risco

<!-- editorial:problema -->

## Enunciado resumido

O território de um país é um retângulo, e os $N$ rios são segmentos paralelos aos lados. Para uma distância $r$, cada rio preserva o retângulo que se estende $r$ unidades além dele em todas as direções. Ache o menor inteiro $r$ em que a área preservada, dentro do território, é pelo menos $P\%$ do total.

**Limites:** $1 \le N \le 10^4$, $1 \le P \le 100$ e coordenadas inteiras de $0$ a $10^5$. Os rios estão dentro do território. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se $r$ aumenta, a área preservada pode diminuir? O que isso permite?

??? dica "Dica 2"

    Com $r$ fixo, cada rio vira um retângulo. O problema passa a ser a área de uma união de retângulos.

??? dica "Dica 3"

    Cuidado com o que passa da borda do território e com a comparação da porcentagem.

## Solução

**Por que testar todos os $r$ falha.** São até $10^5$ valores, e calcular a área de cada um já é trabalhoso.

**Busca binária na resposta.** Aumentar $r$ só aumenta os retângulos, então a área preservada nunca diminui. Se $r$ basta, qualquer valor maior também basta. Procuramos o primeiro que basta, com cerca de $17$ testes. Com $r = 10^5$, um rio sozinho já cobre o território inteiro, e a busca tem um limite superior seguro. Com $r = 0$, a área é zero, e como $P \ge 1$ isso nunca basta.

**Testar um $r$.** O rio de $(x_1, y_1)$ a $(x_2, y_2)$ vira o retângulo de $(x_1 - r, y_1 - r)$ a $(x_2 + r, y_2 + r)$. Recorte cada um nos limites do território e calcule a área da **união**. É o problema [Area of Rectangles](cses-1741.md).

**Varredura.** Imagine uma reta vertical andando da esquerda para a direita. Entre dois eventos seguidos, a parte coberta da reta não muda. A área nessa faixa é o comprimento coberto vezes a largura da faixa. Os eventos são os lados verticais: no lado esquerdo o retângulo **entra**, e no direito, **sai**.

**O comprimento coberto.** Precisamos de uma estrutura sobre o eixo $y$ que aceite "cobrir" e "descobrir" um intervalo e informe quanto está coberto por pelo menos um. Usamos uma *segment tree* em que cada nó guarda:

- `vezes`: quantos retângulos cobrem o trecho do nó **por inteiro**, sem que isso esteja anotado mais acima;
- `coberto`: o comprimento coberto dentro do trecho.

Se `vezes` é maior que zero, o trecho todo está coberto. Se é zero, o valor é a soma dos dois filhos. A raiz dá a resposta.

**Por que não é preciso propagar.** Um retângulo sai exatamente do intervalo em que entrou. A saída visita os mesmos nós da entrada e desfaz as mesmas somas. Nada precisa ser empurrado para os filhos.

**Comparar sem fração.** A condição é $\text{área} / \text{total} \ge P / 100$. Com inteiros, compare $100 \cdot \text{área} \ge P \cdot \text{total}$. Os produtos chegam a $10^{12}$.

!!! exemplo "Exemplo: primeiro exemplo da prova, com P = 50"

    O território vai de $(1, 1)$ a $(15, 15)$ e tem área $14 \cdot 14 = 196$. É preciso preservar pelo menos $98$.

    | $r$ | Área preservada | Porcentagem |
    |---|---|---|
    | 3 | 60 | 30,6% |
    | 4 | 80 | 40,8% |
    | 5 | 102 | 52,0% |

    A resposta é $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log R \cdot N \log(N Y)}$

**Memória:** $\bigO{N + Y}$

</div>

$R = 10^5$ é a maior distância testada, e $Y$, a altura do território. O nosso maior teste levou cerca de 0,2 s.

## Código

```cpp title="Florestas em Risco"
--8<-- "editoriais/problemas/beecrowd-2967.cpp"
```

!!! cuidado "Erros comuns"

    -   Não recortar os retângulos. A área fora do território contaria.

    -   Supor que a primeira ponta de cada rio é a menor. O enunciado não garante, e o código ordena as duas.

    -   Somar as áreas sem descontar as sobreposições.

    -   Escrever `area / total * 100` com inteiros. A primeira divisão dá zero sempre que a área é menor que o total.

**No guia:** [Seção 15.11](../../15-geometria/varredura.md) (*sweep line*), [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md#busca-binária-na-resposta) (busca binária na resposta) e [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md) (adaptar a *segment tree*).

**Testes:** os 2 exemplos oficiais, 300 casos aleatórios com até 4 rios contra a contagem de quadradinhos para cada $r$ e dois casos com $N = 10^4$ e território máximo. Sem envio ao juiz.
