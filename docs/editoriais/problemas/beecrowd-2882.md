---
title: "Gasolina"
description: "Editorial em português de Gasolina, da primeira fase da Maratona SBC de 2018."
problema: https://judge.beecrowd.com/pt/problems/view/2882
---

# Gasolina

<!-- editorial:problema -->

## Enunciado resumido

Há $P$ postos, cada um com uma demanda de gasolina, e $R$ refinarias, cada uma com um estoque. Para $C$ pares de posto e refinaria é dado o tempo de viagem. Os outros pares são proibidos. Um posto pode receber de várias refinarias, e todos os caminhões saem ao mesmo tempo. Ache o menor tempo em que todas as demandas ficam atendidas, ou $-1$ se for impossível.

**Limites:** $1 \le P, R \le 1000$, $1 \le C \le 20\,000$, demandas e estoques de $1$ a $10^4$ e tempos de $1$ a $10^6$. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O tempo total é o da viagem mais demorada, e não a soma. Se alguém lhe desse um limite de tempo, que pares você poderia usar?

??? dica "Dica 2"

    Se dá para abastecer em $T$ minutos, também dá em $T + 1$. Que técnica aproveita isso?

??? dica "Dica 3"

    Com o limite fixado, resta decidir quanto cada refinaria manda a cada posto, sem passar do estoque. Que modelo distribui quantidades assim?

## Solução

**Por que a escolha gulosa falha.** Atender cada posto pela refinaria mais próxima pode gastar o estoque de que outro posto depende. As escolhas precisam ser feitas em conjunto.

**Fixar o tempo.** As viagens são simultâneas, então o tempo final é o da mais longa. Troque a pergunta "qual é o menor tempo?" por "**dá para abastecer tudo só com viagens de até $T$ minutos?**". Aumentar $T$ só libera mais pares. Se a resposta é sim para um $T$, é sim para todos os maiores, e podemos fazer busca binária em $T$.

**Decidir com fluxo.** Para um $T$ fixo, monte uma rede:

- da fonte $s$ para cada refinaria, com capacidade igual ao **estoque**;
- de cada refinaria para os postos que ela alcança em até $T$, com a demanda do posto como capacidade, já que ele não recebe mais que isso;
- de cada posto para o destino $t$, com capacidade igual à **demanda**.

Um fluxo nessa rede é uma distribuição de gasolina que respeita os estoques. Todos os postos ficam atendidos exatamente quando o fluxo máximo é igual à **soma das demandas**, porque só assim toda aresta que chega a $t$ fica cheia.

**Montando a busca.** Primeiro teste $T = 10^6$, com todos os pares liberados. Se não basta, a resposta é $-1$. Senão, são cerca de $20$ passos de busca binária, cada um com um fluxo máximo calculado pelo algoritmo de Dinic. A rede tem no máximo $2002$ vértices e $22\,000$ arestas.

!!! exemplo "Exemplo: primeiro exemplo da prova, com T = 4"

    <figure class="figura" markdown="span">
    ![Rede de fluxo. A fonte manda 30 de 30 para a refinaria 1 e 10 de 20 para a refinaria 2. A refinaria 1 manda 20 ao posto 1 e 10 ao posto 3. A refinaria 2 manda 10 ao posto 2. Todos os postos mandam sua demanda ao destino.](../../assets/figuras/editoriais/problemas/beecrowd-2882.svg){ .diagrama }
    </figure>

    Em $30/30$, o primeiro número é o fluxo, e o segundo, a capacidade. Nas arestas do meio está só o fluxo. O total é $40$, a soma das demandas $20 + 10 + 10$, então $T = 4$ basta.

    Com $T = 3$ não dá: os dois pares do posto $3$ levam $4$ e $5$ minutos, e ele fica sem nenhuma refinaria. A resposta é $4$.

    Repare no papel do conjunto. O posto $2$ está mais perto da refinaria $1$, a $1$ minuto. Se recebesse dela, faltaria gasolina para os postos $1$ e $3$ dentro dos $4$ minutos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log T_{\max} \cdot F(P + R,\; P + R + C)}$

**Memória:** $\bigO{P + R + C}$

</div>

Aqui $F(V, E)$ é o custo de um fluxo máximo. O limite teórico do Dinic, $V^2 E$, é muito pessimista: no maior caso que testamos, todos os fluxos juntos levaram menos de 0,1 s.

## Código

```cpp title="Gasolina"
--8<-- "editoriais/problemas/beecrowd-2882.cpp"
```

!!! cuidado "Erros comuns"

    -   Minimizar a soma dos tempos com fluxo de custo mínimo. O enunciado quer o **maior** tempo usado, e não o total.

    -   Usar emparelhamento, com uma refinaria por posto. Um posto pode juntar gasolina de várias.

    -   Trocar a ordem da leitura. Em cada linha, o posto vem antes da refinaria.

    -   Esquecer de refazer a rede a cada $T$. O fluxo anterior deixa as capacidades alteradas.

    -   Comparar o fluxo com a soma dos estoques. Pode sobrar gasolina.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md#busca-binária-na-resposta) (busca binária na resposta), [Seção 9.3](../../09-fluxo-e-emparelhamento/dinic.md) (Dinic) e [Seção 9.8](../../09-fluxo-e-emparelhamento/modelagem.md) (modelagem com fluxo).

**Testes:** os 3 exemplos oficiais, 400 casos aleatórios com até 4 postos e 4 refinarias, 166 deles impossíveis, contra a condição de corte verificada em todos os grupos de postos, e três casos com $P = R = 1000$ e $C = 20\,000$. Sem envio ao juiz.
