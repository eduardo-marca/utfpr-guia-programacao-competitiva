---
title: "Survey Tabulation"
description: "Editorial em português de Survey Tabulation, do AtCoder Beginner Contest 471."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Survey Tabulation

<!-- editorial:abc471/b -->

## Enunciado resumido

Uma pesquisa recebeu $N$ respostas, e cada uma é uma palavra formada por letras. Duas respostas são iguais quando só diferem no uso de maiúsculas e minúsculas. Quantas pessoas deram a resposta mais comum?

**Limites:** $1 \le N \le 100$; cada resposta tem de $1$ a $10$ letras, maiúsculas ou minúsculas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se todas as respostas já estivessem em minúsculas, como você contaria as repetidas?

??? dica "Dica 2"

    Transforme cada resposta em uma forma padrão antes de contar.

## Solução

Duas respostas são iguais exatamente quando ficam idênticas depois de passarmos todas as letras para minúsculas. Essa versão serve de representante do grupo.

Para cada palavra lida, passamos as letras para minúsculas e somamos $1$ ao contador dela, em um `map<string, int>`. A resposta é o maior contador. Como eles só crescem, podemos atualizar o máximo durante a leitura.

Com $N \le 100$, comparar todos os pares também passaria. O `map` é mais curto e continua rápido para $N$ grande.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As respostas viram `arc`, `abc`, `ahc`, `abc`, `beginner`, `abc` e `ahc`. O contador de `abc` chega a $3$, o de `ahc` a $2$ e os outros ficam em $1$. A resposta é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N L \log N}$

**Memória:** $\bigO{N L}$

</div>

Aqui, $L \le 10$ é o tamanho máximo de uma palavra.

## Código

```cpp title="Survey Tabulation"
--8<-- "editoriais/abc471/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Padronizar só a primeira letra. As palavras podem misturar maiúsculas e minúsculas em qualquer posição, como em `AbC`.

    -   Percorrer com `for (char c : s)`, sem o `&`. O laço altera cópias das letras, e a string continua igual.

    -   Imprimir a palavra mais comum. O problema pede a quantidade.

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md), sobre `map` e os outros contêineres associativos.

**Testes:** os 2 exemplos oficiais e 3000 casos aleatórios contra a comparação de todos os pares. Sem envio ao juiz.
