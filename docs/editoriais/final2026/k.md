---
title: "Kayaking"
description: "Editorial em português de Kayaking, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Kayaking

<!-- editorial:final2026/k -->

## Enunciado resumido

Um rio é uma grade $2 \times N$ cercada por bordas, cada uma livre ou com obstáculo. Cada célula leva a uma das quatro vizinhas, e algumas direções são desconhecidas. Uma célula é segura se a correnteza a leva a uma borda livre, e não a um obstáculo ou a um ciclo. Para cada $k$ de $0$ a $2N$, conte as configurações com exatamente $k$ células seguras, módulo $998\,244\,353$. **Limite:** $N \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Da esquerda para a direita, o destino de uma célula pode depender de colunas que você ainda não viu. E se você adivinhasse se ela é segura?

??? dica "Dica 2"

    Com os palpites feitos, que condição entre células vizinhas confirma que eles estão certos?

??? dica "Dica 3"

    Só os ciclos marcados como seguros passam por essa conferência. Que ciclos cabem em duas linhas, e o que o estado precisa guardar para proibi-los?

## Solução

**O problema da DP direta.** Indo da esquerda para a direita, o destino de uma célula pode depender de colunas ainda não vistas. Guardar quantas células esperam resposta em cada linha deixaria o estado grande demais.

**Dê um palpite.** Para cada célula, escolha a direção *e* se ela é segura, e já some as seguras. Depois só é preciso conferir que o palpite bate: a célula tem o mesmo rótulo da vizinha para onde aponta, e o rótulo da borda é conhecido.

**Os ciclos.** Em um ciclo, todos inseguros é o rótulo certo, mas todos seguros também passaria na conferência. É só isso que falta proibir. Em duas linhas, há três tipos de ciclo:

-   duas células vizinhas na mesma linha, uma apontando para a outra;

-   as duas células de uma coluna, uma apontando para a outra;

-   um retângulo, que vai por uma linha e volta pela outra.

O último pede um bit a mais no estado: há um retângulo aberto, com células marcadas como seguras.

**Estado.** Os dois rótulos da coluna, quais células apontam para a direita e o bit do retângulo: no máximo $32$ combinações, e muitas nunca aparecem. Para cada uma, um vetor com a contagem por número de seguras. Primeiro ache quantas escolhas de direção levam de um estado a outro, e só depois percorra os vetores.

**Cada configuração conta uma vez.** Fora dos ciclos, o rótulo é determinado pela borda, e nos ciclos só resta um. Logo, há exatamente um conjunto de palpites válido por configuração.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Kayaking"
--8<-- "editoriais/final2026/k.cpp"
```

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md).
