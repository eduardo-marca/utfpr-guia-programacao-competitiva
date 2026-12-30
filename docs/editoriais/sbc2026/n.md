---
title: "Chaves da Nlogônia"
description: "Editorial em português de Chaves da Nlogônia, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Chaves da Nlogônia

<!-- editorial:sbc2026/n -->

## Enunciado resumido

Dada uma árvore com $N$ estações, distribua chaves entre elas, usando no máximo $2N$ chaves diferentes. Para todo par $u$, $w$, considere as chaves que as duas têm em comum: uma estação $v$ deve ter todas elas se, e somente se, está no caminho entre $u$ e $w$. Imprima as chaves de cada estação. **Limites:** $2 \le N \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Fixe uma chave e olhe para as estações que a têm. Que forma esse conjunto precisa ter?

??? dica "Dica 2"

    O limite é de $2N$ chaves, e há $N - 1$ cabos. O que acontece com a árvore quando você corta um cabo?

??? dica "Dica 3"

    Se $v$ está fora do caminho entre $u$ e $w$, que cabo separa $v$ dos dois?

## Solução

**O que uma chave pode ser.** Olhe para o conjunto das estações que têm uma certa chave. Pela primeira regra, se $u$ e $w$ estão nele, todo o caminho entre elas também está: o conjunto é *conexo*. Qualquer subárvore conexa serve. Falta escolher poucas que bloqueiem tudo o que está fora dos caminhos.

**O limite sugere a resposta.** São $2N$ chaves para $N - 1$ cabos: duas por cabo. Ao cortar um cabo, a árvore se divide em dois lados, e cada lado recebe uma chave própria. São $2(N - 1)$ chaves, e cada estação fica com uma por cabo.

**Por que funciona.** Os dois lados são conexos, então a primeira regra vale. Para a segunda, tome $v$ fora do caminho entre $u$ e $w$. O caminho que vai de $v$ até o trajeto entra nele por um último cabo. Corte esse cabo: $u$ e $w$ ficam do mesmo lado, e $v$, do outro. A chave do lado de $u$ e $w$ é comum às duas, e $v$ não a tem.

**Uma tentativa que falha.** Uma chave por cabo, dada às duas pontas dele, bloqueia bem os vizinhos. Mas duas estações distantes não têm nada em comum, e nesse caso qualquer estação lê a mensagem.

**Implementação.** Para o cabo entre $x$ e o seu pai, um lado é a subárvore de $x$. Percorrendo os vértices com os pais antes dos filhos, $v$ está nela se $v = x$ ou se o pai de $v$ está. A saída já tem $N(N - 1)$ números, então $\bigO{N^2}$ é o melhor possível para esta construção. Ela difere da saída do exemplo da prova, e o juiz aceita qualquer uma válida.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="Chaves da Nlogônia"
--8<-- "editoriais/sbc2026/n.cpp"
```

**No guia:** [Seção 8.1](../../08-arvores/propriedades.md).
