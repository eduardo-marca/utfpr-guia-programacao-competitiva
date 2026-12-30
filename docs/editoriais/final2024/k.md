---
title: "Kool Strings"
description: "Editorial em português de Kool Strings, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Kool Strings

<!-- editorial:final2024/k -->

## Enunciado resumido

Dada uma string binária $S$, troque o menor número de caracteres para que não haja $K$ ou mais iguais seguidos. Imprima o número de trocas e a string obtida. **Limites:** $2 \le K \le |S| \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Em um bloco de $t$ caracteres iguais, quantas trocas são necessárias, no mínimo? Onde colocá-las?

??? dica "Dica 2"

    O que acontece com o bloco seguinte se a última troca cai na borda do bloco?

??? dica "Dica 3"

    Teste o seu conserto com $K = 2$. Quantas strings são possíveis nesse caso?

## Solução

**Um bloco de cada vez.** Num bloco de $t$ caracteres iguais, cada $K$ seguidos precisam de uma troca, então são pelo menos $\floor{t / K}$. Trocar o de número $K$, o de número $2K$, e assim por diante, atinge esse limite: entre duas trocas sobram $K - 1$ iguais.

**O detalhe da borda.** Se $t$ é múltiplo de $K$, a última troca cai no último caractere do bloco, que passa a ser igual ao bloco *seguinte* e o aumenta. Em `00001111` com $K = 4$, isso daria `00011111`, pior que antes. Nesse caso, troque o penúltimo: ele fica isolado, e o último continua separando os blocos.

**Por que $K = 2$ é diferente.** Com $K = 2$, o caractere trocado encosta nos dois vizinhos, e o conserto acima cria outro par igual. Mas então só há duas strings possíveis, as alternadas: conte as diferenças para uma delas, $d$, e escolha entre $d$ e $|S| - d$.

**Como achar esse caso na prova.** Foram $1149$ envios para $221$ aceitos. Uma força bruta com strings de até $10$ caracteres mostra os dois problemas em segundos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="Kool Strings"
--8<-- "editoriais/final2024/k.cpp"
```

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md).
