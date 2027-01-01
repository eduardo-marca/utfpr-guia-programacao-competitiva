---
title: "Enclose All"
description: "Editorial em português de Enclose All, do AtCoder Beginner Contest 151, problema F."
problema: https://atcoder.jp/contests/abc151/tasks/abc151_f
---

# Enclose All

<!-- editorial:problema -->

## Enunciado resumido

Dados $N$ pontos do plano, encontre o menor raio de um círculo que contém todos. Pontos na borda contam.

**Limites:** $2 \le N \le 50$ e coordenadas inteiras de 0 a 1000. Erro de até $10^{-6}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se nenhum ponto está na borda, o círculo é o menor possível?

??? dica "Dica 2"

    E se só um está na borda? Quantos pontos precisam segurar o círculo?

??? dica "Dica 3"

    Com 50 pontos, quantos pares e trios existem?

## Solução

**O que segura o círculo.** Pense no menor círculo.

- Se nenhum ponto está na borda, dá para diminuir o raio.
- Se só um está na borda, mova o centro um pouco na direção dele e diminua.
- Com dois na borda, se eles não são as pontas de um diâmetro, mova o centro em direção ao meio dos dois e diminua.

Então o menor círculo é de um destes tipos:

1. tem **dois** pontos como diâmetro, e o centro é o ponto médio;
2. passa por **três** pontos, e o centro está à mesma distância dos três.

**Testar os candidatos.** Há 1225 pares e 19600 trios. Para cada centro candidato, o raio necessário é a distância até o ponto mais longe. A resposta é o menor desses raios. Não há risco de aceitar um raio pequeno demais, porque ele sempre cobre todos os pontos.

**O centro de três pontos.** Coloque o primeiro na origem, e sejam $b$ e $c$ os outros dois. Um ponto $p$ à mesma distância da origem e de $b$ satisfaz $|p|^2 = |p - b|^2$, que se simplifica para

$$2\,(b_x p_x + b_y p_y) = b_x^2 + b_y^2$$

Com $c$, sai outra equação igual. São duas equações com duas incógnitas, e a regra de Cramer dá a fórmula do código. Se $d = 0$, os três estão alinhados e não existe círculo que passe por eles.

<figure class="figura" markdown="span">
![Círculo de centro (2, 1) que passa pelos pontos (0, 0), (4, 0) e (1, 3).](../../assets/figuras/editoriais/problemas/abc151-f.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: (0, 0), (4, 0) e (1, 3)"

    | Candidato | Centro | Raio para cobrir todos |
    |---|---|---:|
    | (0, 0) e (4, 0) | (2; 0) | 3,162 |
    | (0, 0) e (1, 3) | (0,5; 1,5) | 3,808 |
    | (4, 0) e (1, 3) | (2,5; 1,5) | 2,915 |
    | os três | (2; 1) | **2,236** |

    O círculo que passa pelos três é o menor, com raio $\sqrt{5}$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^4}$

**Memória:** $\bigO{N}$

</div>

São cerca de $10^6$ distâncias. Para muitos pontos, o algoritmo de Welzl, que sorteia a ordem, acha o círculo em tempo esperado $N$. Ele está na seção de círculos.

**Busca ternária.** Fixado o $x$ do centro, a maior distância tem um só mínimo em $y$, e o resultado também tem um só mínimo em $x$. Duas buscas ternárias, uma dentro da outra, também resolvem.

## Código

```cpp title="Enclose All"
--8<-- "editoriais/problemas/abc151-f.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar a média dos pontos como centro. Ela não é o centro do menor círculo.

    -   Testar só os trios. Com dois pontos, não há nenhum, e em triângulos obtusos o diâmetro é melhor.

    -   Dividir por zero em três pontos alinhados.

**No guia:** [Seção 15.12](../../15-geometria/circulos.md) (círculos).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra a busca ternária e dois casos com $N = 50$, um deles com todos os pontos alinhados (0,02 s). Sem envio ao juiz.
