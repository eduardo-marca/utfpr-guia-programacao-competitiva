---
title: "Buying in Bulk, Little by Little"
description: "Editorial em português de Buying in Bulk, Little by Little, do AtCoder Beginner Contest 490."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Buying in Bulk, Little by Little

<!-- editorial:abc490/e -->

## Enunciado resumido

Há $N$ pilhas de camisetas em fila; a pilha $i$ tem $A_i$ camisetas. Em cada compra, escolhemos de $1$ a $K$ pilhas consecutivas, todas com pelo menos uma camiseta, e levamos uma camiseta de cada. Calcule o menor número de compras que esvazia todas as pilhas.

**Limites:** $1 \le K \le N \le 2 \cdot 10^5$; $0 \le A_i \le 10^9$; algum $A_i$ é pelo menos $1$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Desenhe cada compra como uma barra horizontal sobre as pilhas que ela cobre. Quantas barras passam sobre a pilha $i$?

??? dica "Dica 2"

    Percorra as pilhas da esquerda para a direita, mantendo as compras “abertas”. Quando você é obrigado a abrir uma compra nova? E a fechar?

??? dica "Dica 3"

    Quando é preciso fechar algumas, quais você prefere manter abertas?

## Solução

**Reformulação.** Cada compra é um intervalo de no máximo $K$ pilhas, e a pilha $i$ precisa ser coberta por exatamente $A_i$ intervalos. A regra de que as pilhas escolhidas não estejam vazias se cumpre sozinha: enquanto falta fazer uma compra que cobre a pilha $i$, ainda há camiseta nela. A ordem das compras, portanto, não importa.

**Varredura.** Percorremos as pilhas da esquerda para a direita e mantemos os intervalos abertos, isto é, os que ainda podem continuar. Na pilha $i$:

1.  os que já cobriram $K$ pilhas terminam;

2.  se sobraram mais de $A_i$ abertos, fechamos o excesso, começando pelos **mais antigos**;

3.  se sobraram menos de $A_i$, abrimos os que faltam. Cada um é uma compra nova.

**Por que está correto.** Duas trocas transformam qualquer solução ótima na do guloso, sem aumentar o número de compras.

-   *Não fechar à toa.* Suponha que a solução fecha o intervalo $I$ antes da pilha $i$, embora $I$ ainda possa continuar, e abre $J$ em $i$. Estendemos $I$ sobre as pilhas de $J$ até onde $K$ permitir e encurtamos $J$ pela esquerda. Se $I$ alcança o fim de $J$, este some.

-   *Fechar os antigos.* Suponha que a solução fecha um intervalo novo $J$ e mantém um mais antigo $I$. Trocamos as continuações: $I$ termina agora e $J$ segue até onde $I$ iria. Como $J$ começou depois, o seu comprimento é menor que o de $I$ e respeita $K$.

**Por que as ideias ingênuas falham.** Simular compra por compra é inviável: a resposta chega a $2 \cdot 10^5 \cdot 10^9 = 2 \cdot 10^{14}$. E fechar os mais *novos* dá resposta errada, como mostra o exemplo.

**Implementação.** Os intervalos que começam na mesma pilha são iguais, então guardamos pares (pilha inicial, quantidade) em uma fila. O mais antigo fica na frente, que é de onde saem tanto os vencidos quanto o excesso. Cada pilha insere no máximo um par, e cada par sai uma vez: o total é $\bigO{N}$, mesmo com o laço interno.

!!! exemplo "Exemplo: a escolha de quem fechar"

    Seja $K = 3$ e $A = (1, 2, 1, 1)$. A pilha 1 abre a compra $a$ e a pilha 2 abre a compra $b$. Na pilha 3, só uma pode continuar. À esquerda, o guloso fecha $a$; à direita, fechamos $b$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc490/e-1.svg){ .diagrama }
    </figure>

    Na pilha 4, a compra $b$ ainda tem espaço, pois cobriu só as pilhas 2 e 3. Já a compra $a$ cobriu três pilhas e venceu, o que obriga a abrir $c$.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    $K = 3$ e $A = (1, 2, 3, 3, 2, 1)$. As pilhas 1, 2 e 3 abrem uma compra cada. Na pilha 4, a primeira vence e abrimos outra. Nas pilhas 5 e 6 vencem a segunda e a terceira, e o número de abertas já é o pedido. Total: $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Buying in Bulk, Little by Little"
--8<-- "editoriais/abc490/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` no contador de compras, que chega a $2 \cdot 10^{14}$.

    -   Usar a fórmula $\sum \max(0, A_i - A_{i-1})$, que ignora o limite $K$. Sem esse limite (quando $K = N$), ela está certa.

    -   Abrir compras novas antes de retirar as vencidas. As vencidas já não cobrem a pilha $i$, e faltariam compras para ela.

    -   Errar a pilha em que o intervalo vence: quem começou em $s$ cobre até $s + K - 1$ e sai ao chegar em $s + K$.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (argumento de troca) e [Seção 2.4](../../02-cpp-e-stl/adaptadores.md) (fila). A análise amortizada é a mesma das filas monotônicas ([Seção 5.1](../../05-estruturas-de-dados/monotonica.md)).

**Testes:** os 3 exemplos oficiais, todos os vetores com $N \le 5$ e $A_i \le 3$, para todo $K$, contra uma busca exata sobre as configurações das pilhas, e 4 casos com $N = 2 \cdot 10^5$. Sem envio ao juiz.
