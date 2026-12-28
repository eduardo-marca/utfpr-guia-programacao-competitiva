---
title: "Abstract"
description: "Editorial em português de Abstract, do AtCoder Beginner Contest 488."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Abstract

<!-- editorial:abc488/b -->

## Enunciado resumido

É dada uma string $S$. Imprima uma string $T$ que tenha cada letra presente em $S$ exatamente uma vez e nenhuma outra letra. Qualquer ordem é aceita.

**Limites:** $1 \le \abs{S} \le 100$; só letras minúsculas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O número de vezes que uma letra aparece em $S$ faz diferença?

??? dica "Dica 2"

    Qual contêiner da STL guarda cada elemento uma única vez?

## Solução

Só importa *quais* letras aparecem, e não quantas vezes. Esse é o conceito de conjunto. Colocamos todas as letras de $S$ num `set<char>`, que descarta as repetidas, e imprimimos os elementos.

A ordem de impressão é livre, então a ordem alfabética do `set` serve. Não tente reproduzir a ordem do exemplo oficial: ela é só uma das respostas possíveis.

!!! exemplo "Exemplo"

    Para $S = \texttt{mississippi}$, o conjunto passa por $\{\texttt{m}\}$, $\{\texttt{i}, \texttt{m}\}$, $\{\texttt{i}, \texttt{m}, \texttt{s}\}$ e, quando chega o primeiro `p`, $\{\texttt{i}, \texttt{m}, \texttt{p}, \texttt{s}\}$. O programa imprime `imps`. O exemplo oficial mostra `pism`, que tem as mesmas letras.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\abs{S} \log \sigma}$

**Memória:** $\bigO{\sigma}$

</div>

Aqui $\sigma = 26$ é o tamanho do alfabeto.

## Código

```cpp title="Abstract"
--8<-- "editoriais/abc488/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `unique` sem ordenar antes: ele só remove repetidos *vizinhos*, e `mississippi` viraria `misisipi`.

    -   Imprimir espaços entre as letras. A resposta é uma única string.

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md), sobre `set` e `map`.

**Testes:** um verificador que aceita qualquer ordem, nos 3 exemplos oficiais e em 3000 strings aleatórias. Sem envio ao juiz.
