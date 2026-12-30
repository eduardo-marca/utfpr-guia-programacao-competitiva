---
title: "Malha Aérea"
description: "Editorial em português de Malha Aérea, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Malha Aérea

<!-- editorial:sbc2023/m -->

## Enunciado resumido

A tabela $n \times n$ (simétrica, com zeros na diagonal) dá o preço do voo direto entre cada par de cidades. Ela é coerente se nenhuma rota com escalas é mais barata que o voo direto. Se não for coerente, imprima $-1$. Se for, imprima quantos voos diretos podem ser removidos ao mesmo tempo sem aumentar o preço de nenhuma viagem. **Limites:** $n \le 100$; preços de $1$ a $1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para a tabela ser coerente, é preciso testar rotas com muitas escalas, ou uma escala basta?

??? dica "Dica 2"

    Um voo pode ser removido quando uma rota com uma escala tem o mesmo preço. Remover vários ao mesmo tempo pode dar errado? Lembre que os preços são positivos.

## Solução

**Uma escala basta.** Se alguma rota com várias escalas é mais barata que o voo direto, então alguma rota com *uma* escala também é mais barata que o voo direto correspondente: numa tabela em que $c_{ij} \le c_{ik} + c_{kj}$ para todos, juntar os trechos da rota dois a dois nunca aumenta o preço, e no fim sobra o voo direto. Então basta testar todos os $k$ para cada par.

**Quais voos removemos.** O voo $i$–$j$ sobra quando algum $k$ dá $c_{ik} + c_{kj} = c_{ij}$. Podemos remover todos eles juntos? Sim: os dois trechos da rota são estritamente mais baratos que $c_{ij}$, porque os preços são positivos. Se um deles também foi removido, troque-o pela rota dele; como os preços só diminuem, o processo termina, numa rota só com voos mantidos e o mesmo preço.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

## Código

```cpp title="Malha Aérea"
--8<-- "editoriais/sbc2023/m.cpp"
```

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md).
