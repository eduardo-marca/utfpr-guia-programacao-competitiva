---
title: "Deciphering WordWhiz"
description: "Editorial em português de Deciphering WordWhiz, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Deciphering WordWhiz

<!-- editorial:final2023/d -->

## Enunciado resumido

Um jogo de adivinhar palavras de cinco letras distintas marca cada letra do palpite: certa e no lugar, certa em outro lugar ou ausente. Dados o dicionário ($N \le 1000$ palavras, a primeira é a secreta) e as marcações de até $10$ palpites, diga quantas palavras poderiam ser cada palpite.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    De quais palavras depende a marcação de um palpite?

??? dica "Dica 2"

    Para uma palavra do dicionário, você consegue calcular a marcação que ela receberia. Quantas dão a mesma do enunciado?

## Solução

A marcação depende só do palpite e da palavra secreta. Calcule a de cada palavra do dicionário e conte quantas dão cada resultado em um `map<string, int>`. Cada palpite é uma consulta. Como as letras de uma palavra são distintas, não há o caso de letra repetida, que complica o jogo original.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + G}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Deciphering WordWhiz"
--8<-- "editoriais/final2023/d.cpp"
```

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md).
