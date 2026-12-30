---
title: "Labirinto"
description: "Editorial em português de Labirinto, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Labirinto

<!-- editorial:sbc2026/l -->

## Enunciado resumido

Construa um labirinto de até $100 \times 100$ em que o menor caminho de `*` a `F` tenha pelo menos $10^5$ movimentos. Além de células livres e paredes, há até $10$ paredes diagonais. Uma `/` liga cima com esquerda e baixo com direita; uma `\` liga cima com direita e baixo com esquerda. Para cada diagonal há um interruptor `X`: o $k$-ésimo, em ordem de leitura, inverte a $k$-ésima diagonal. Andar uma célula e acionar um interruptor custam um movimento cada. Não há entrada, e qualquer labirinto válido serve.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Sem repetir células, o caminho tem no máximo $10^4$ movimentos. Quantas configurações dez diagonais permitem?

??? dica "Dica 2"

    Você precisa de um contador que obrigue o jogador a passar por todas as configurações, sem atalhos. Em que código números seguidos diferem em um bit só?

??? dica "Dica 3"

    Nesse código, quando o bit $j + 1$ pode mudar? Monte um módulo em que o interruptor $j + 1$ só é alcançado nessa situação, e alongue o trecho mais percorrido.

## Solução

**Por que o corredor não basta.** Sem diagonais, o caminho não repete células, e uma grade tem só $10^4$. É preciso obrigar o jogador a passar muitas vezes pelo mesmo lugar. Dez diagonais dão $2^{10}$ configurações: se ele tiver de passar por todas, com umas $100$ células entre uma e outra, chegamos a $10^5$.

**Um contador que não aceita atalhos.** No código de Gray, dois números seguidos diferem num só bit, e a regra para o próximo passo é local: o bit $1$ sempre pode mudar, e o bit $j + 1$ só pode mudar quando o bit $j$ vale $1$ e todos os anteriores valem $0$. Com essas regras, de cada configuração saem no máximo duas mudanças: uma avança e a outra desfaz. As configurações formam uma linha reta, que vai de $00\ldots0$ até a que só tem o último bit em $1$, com $2^{10} - 1 = 1023$ mudanças. Não há caminho mais curto. É o mesmo mecanismo do quebra-cabeça dos anéis chineses.

**A regra em forma de labirinto.** Cada diagonal é um bit, com `/` valendo $0$. O jogador desce por uma coluna e entra em cada diagonal por cima:

```cpp title="Um módulo (diagonal j) e o começo do seguinte"
#./X    '/' (bit 0): sai pela esquerda e desce ao próximo módulo
#.##    '\' (bit 1): sai pela direita, onde está o interruptor j + 1
#..#
##.#
#./X    diagonal j + 1
```

Para chegar ao interruptor $j + 1$, é preciso passar pelas diagonais $1$ a $j - 1$ em $0$ e pela $j$ em $1$: exatamente a regra. O interruptor $1$ fica no topo, sempre acessível. À direita da última diagonal, no lugar do interruptor, fica o `F`.

**As $100$ células.** Metade das mudanças é do bit $1$, e elas se alternam com as outras. Então basta pôr um corredor comprido entre o interruptor $1$ e a primeira diagonal: o jogador o percorre inteiro a cada mudança. A solução usa duas linhas de $58$ células.

**A numeração.** O $k$-ésimo interruptor da leitura pertence à $k$-ésima diagonal. Como os módulos ficam um abaixo do outro e o interruptor $j + 1$ está ao lado da diagonal $j$, as duas ordens coincidem sem nenhum ajuste.

**Confira antes de enviar.** Uma BFS com o estado (célula, lado da diagonal, configuração) tem no máximo $45 \cdot 60 \cdot 4 \cdot 2^{10}$ estados e mede o menor caminho: $126\,793$ movimentos. Num problema de construção sem entrada, escrever esse verificador é mais barato do que uma penalidade.

<div class="complexidade" markdown>

**Tempo:** $\bigO{NM}$

**Memória:** $\bigO{NM}$

</div>

## Código

```cpp title="Labirinto"
--8<-- "editoriais/sbc2026/l.cpp"
```

**No guia:** Seções [7.2](../../07-grafos/bfs.md) e [3.8](../../03-tecnicas-fundamentais/bits.md).
