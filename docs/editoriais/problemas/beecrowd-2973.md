---
title: "Maratona Brasileira de Comedores de Pipoca"
description: "Editorial em português de Maratona Brasileira de Comedores de Pipoca, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2973
---

# Maratona Brasileira de Comedores de Pipoca

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ sacos de pipoca em fila, e o saco $i$ tem $P_i$ pipocas. Uma equipe de $C$ pessoas precisa comer tudo. Cada pessoa fica com um trecho contíguo de sacos (que pode ser vazio), e um saco não pode ser dividido entre duas pessoas. Todas comem ao mesmo tempo, cada uma até $T$ pipocas por segundo. Ache o menor número inteiro de segundos para acabar com a pipoca.

**Limites:** $1 \le N, C \le 10^5$, $1 \le T \le 50$ e $1 \le P_i \le 10^4$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escolher onde cortar a fila parece difícil. Inverta a pergunta: se eu disser que o tempo é $X$ segundos, você sabe dizer se dá?

??? dica "Dica 2"

    Com o tempo fixo em $X$, cada pessoa come no máximo $X \cdot T$ pipocas. Como usar o menor número de pessoas?

??? dica "Dica 3"

    Se $X$ segundos bastam, $X + 1$ também bastam. O que essa propriedade permite fazer?

## Solução

**Por que a ideia ingênua falha.** Há uma quantidade exponencial de jeitos de cortar a fila. Uma divisão "justa", com $\text{total}/C$ para cada pessoa, também não resolve: os sacos não podem ser divididos, e o corte ideal pode cair no meio de um deles.

**Inverter a pergunta.** Em vez de procurar o tempo, fixamos um tempo $X$ e perguntamos: *dá para comer tudo em $X$ segundos?* Agora cada pessoa tem um limite de $X \cdot T$ pipocas, e queremos saber se $C$ pessoas bastam.

**Testar um tempo com um guloso.** Percorremos os sacos da esquerda para a direita. A pessoa atual pega o próximo saco enquanto couber no limite dela. Quando não cabe, começa a próxima pessoa. No fim, comparamos o número de pessoas usadas com $C$. Se um único saco passa do limite, a resposta é não.

*Por que o guloso usa o mínimo de pessoas.* Compare com qualquer outra divisão válida. A primeira pessoa do guloso vai pelo menos tão longe quanto a primeira da outra divisão, porque só para quando o próximo saco não cabe. A segunda, então, começa no mesmo ponto ou mais à frente, e também termina pelo menos tão longe. Isso se repete para todas: depois de $k$ pessoas, o guloso nunca está atrás. Logo ele não precisa de mais pessoas do que a outra divisão.

**Busca binária na resposta.** Se $X$ segundos bastam, qualquer tempo maior também basta, com a mesma divisão. Os tempos formam uma sequência *não, não, …, não, sim, sim, …*, e queremos o primeiro *sim*. A cada passo testamos o meio: se serve, a resposta é ele ou um menor; se não serve, é maior.

Os extremos são $1$ e o total de pipocas. Com esse tempo, uma pessoa sozinha come tudo, mesmo com $T = 1$. O total é no máximo $10^9$, então são cerca de $30$ testes.

!!! exemplo "Exemplo: sacos 5, 8, 3, 10, 7, com C = 3 e T = 4"

    <figure class="figura" markdown="span">
    ![Com X = 3, o limite é 12 e o guloso forma os grupos 5, 8+3, 10 e 7, com quatro pessoas. Com X = 4, o limite é 16 e os grupos são 5+8+3, 10 e 7, com três pessoas.](../../assets/figuras/editoriais/problemas/beecrowd-2973.svg){ .diagrama }
    </figure>

    O total é $33$, e a busca começa em $[1, 33]$:

    | Intervalo | Meio | Limite | Pessoas | Serve? |
    |---|---|---|---|---|
    | $[1, 33]$ | 17 | 68 | 1 | sim |
    | $[1, 17]$ | 9 | 36 | 1 | sim |
    | $[1, 9]$ | 5 | 20 | 2 | sim |
    | $[1, 5]$ | 3 | 12 | 4 | não |
    | $[4, 5]$ | 4 | 16 | 3 | sim |

    Sobra $[4, 4]$, e a resposta é $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log(\textstyle\sum P_i)}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Maratona Brasileira de Comedores de Pipoca"
--8<-- "editoriais/problemas/beecrowd-2973.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular $X \cdot T$ em `int`. O produto chega a $5 \cdot 10^{10}$.

    -   Não tratar o saco maior que o limite. Sem esse teste, o guloso abre uma pessoa nova, coloca o saco nela mesmo assim e aceita um tempo impossível.

    -   Parar o limite superior em $10^4$, o maior saco. Com $C = 1$, uma pessoa come tudo, e o tempo pode chegar a $10^9$.

    -   Exigir que todas as pessoas comam. Trechos vazios são permitidos, então basta usar **no máximo** $C$.

    -   Fazer `lo = meio` no lugar de `lo = meio + 1`. Com dois valores no intervalo, o laço não termina.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md#busca-binaria-na-resposta) (busca binária na resposta) e [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos).

**Testes:** os 3 exemplos oficiais, 400 casos aleatórios com até 7 sacos contra todas as divisões possíveis e um caso com $10^5$ sacos. Sem envio ao juiz.
