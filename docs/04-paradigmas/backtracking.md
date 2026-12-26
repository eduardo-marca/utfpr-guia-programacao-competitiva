# Backtracking e poda

<!-- apostila:inicio -->

O **backtracking** (retrocesso) constrói a solução passo a passo, recursivamente. A cada passo, tenta cada opção possível; se a opção leva a um estado inválido, ela é descartada *imediatamente*, sem explorar o que viria depois. Essa **poda** é o que torna o backtracking muito mais rápido que gerar todas as soluções completas e testá-las só no fim.

<a id="alg-backtracking" class="ancora"></a>

```text title="Algoritmo · Esquema geral do backtracking"
procedimento Resolver(estado)
    se estado é uma solução completa então
        registre a solução   // ou conte, ou pare
        retorne
    para cada opção possível no estado atual faça
        se a opção é compatível com o estado então   // poda
            aplique a opção
            Resolver(novo estado)
            desfaça a opção   // retrocesso
```

## N rainhas

**Problema.** De quantas formas é possível colocar $n$ rainhas em um tabuleiro $n \times n$ de modo que nenhuma ataque outra (na mesma linha, coluna ou diagonal)?

Como cada linha tem exatamente uma rainha, colocamos uma por linha, de cima para baixo. Na linha $i$, tentamos cada coluna $c$ que não esteja atacada por rainhas das linhas anteriores. Para testar isso em $\bigO{1}$, mantemos três vetores de ocupação: colunas, diagonais “$\backslash$” (em que $i - c$ é constante) e diagonais “$/$” (em que $i + c$ é constante).

<a id="cod-n-rainhas" class="ancora"></a>

```cpp title="Código 4.2 · N rainhas por backtracking"
--8<-- "04-paradigmas/n-rainhas.cpp"
```

Sem poda, haveria $n^n$ (ou $n!$, com uma por coluna) posicionamentos a testar; com ela, a árvore de busca é muito menor: para $n = 8$, a função é chamada $2057$ vezes, e $n = 13$ roda em uma fração de segundo.

## Sudoku

Para resolver um sudoku, preenchemos as células vazias uma a uma, tentando os dígitos que ainda não aparecem na linha, na coluna e no bloco $3 \times 3$. Duas ideias tornam o resolvedor do [Código 4.3](#cod-sudoku) rápido:

-   **Máscaras de bits** para os dígitos usados em cada linha, coluna e bloco: os candidatos de uma célula são `~(lin[i] | col[j] | bloco[b]) & 0x3FE` (bits 1 a 9), calculados em $\bigO{1}$.

-   **Escolher a célula mais restrita.** Em vez de preencher na ordem, escolhemos a célula vazia com *menos* candidatos. Se ela não tem nenhum, a poda acontece na hora; se tem um só, não há ramificação. Essa heurística reduz a árvore de busca drasticamente.

<a id="cod-sudoku" class="ancora"></a>

```cpp title="Código 4.3 · Resolvedor de sudoku"
--8<-- "04-paradigmas/sudoku.cpp"
```

!!! dica "Dica"

    Técnicas gerais de poda: (1) ordenar as opções para tentar primeiro as mais promissoras; (2) em problemas de otimização, interromper um ramo quando uma estimativa otimista do que ainda pode ser ganho não supera a melhor solução encontrada; (3) explorar simetrias (no tabuleiro de rainhas, basta testar metade das colunas na primeira linha e dobrar).

!!! cuidado "Cuidado"

    Esquecer de *desfazer* uma alteração ao voltar da recursão é o erro mais comum em backtracking. Toda modificação feita antes da chamada recursiva deve ser revertida depois dela.

<!-- apostila:fim -->
