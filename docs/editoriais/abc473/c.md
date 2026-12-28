---
title: "Change Schools"
description: "Editorial em português de Change Schools, do AtCoder Beginner Contest 473."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Change Schools

<!-- editorial:abc473/c -->

## Enunciado resumido

Uma escola tem $K$ turmas e $N$ alunos, e o aluno $i$ está na turma $A_i$. Takahashi vai entrar em uma das turmas, à escolha dele. Ele fica feliz se, depois disso, nenhuma turma tiver mais alunos do que a dele. Conte em quantas turmas ele ficaria feliz.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le K \le N$; $1 \le A_i \le K$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se Takahashi entra na turma $t$, o tamanho de quais turmas muda?

??? dica "Dica 2"

    Comparar a turma dele com todas as outras é o mesmo que comparar com uma só. Qual?

## Solução

Seja $q_t$ a quantidade de alunos da turma $t$ antes da chegada de Takahashi, e seja $M$ o maior desses valores.

Se ele entra na turma $t$, ela passa a ter $q_t + 1$ alunos e as outras não mudam. Ele fica feliz quando $q_t + 1 \ge q_u$ para toda outra turma $u$.

**Basta comparar com $M$.** A condição é a mesma que $q_t + 1 \ge M$:

-   se $q_t + 1 \ge M$, então $q_t + 1$ é pelo menos tão grande quanto qualquer $q_u$;

-   se $q_t + 1 < M$, a turma de tamanho $M$ não é a $t$, porque $q_t < M$, e ela continua maior que a dele.

Contamos as turmas com $q_t \ge M - 1$, ou seja, as maiores e as que têm um aluno a menos.

**Por que a ideia ingênua falha.** Para cada turma, percorrer todas as outras custa $K^2$, que chega a $4 \cdot 10^{10}$. O máximo é o mesmo para todas e pode ser calculado uma vez só.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $K = 5$ e $A = (3, 3, 5, 5, 4, 4, 3, 2)$, a maior turma tem $M = 3$ alunos:

    | turma $t$ | 1 | 2 | 3 | 4 | 5 |
    |---|---|---|---|---|---|
    | $q_t$ | 0 | 1 | 3 | 2 | 2 |
    | $q_t + 1$ | 1 | 2 | 4 | 3 | 3 |
    | feliz? | não | não | sim | sim | sim |

    A resposta é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + K}$

**Memória:** $\bigO{K}$

</div>

## Código

```cpp title="Change Schools"
--8<-- "editoriais/abc473/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar só as turmas de tamanho $M$. Uma turma com $M - 1$ alunos empata com a maior depois da chegada dele, e o empate serve.

    -   Somar $1$ a uma turma e não desfazer antes de testar a próxima. O código não altera as contagens: compara $q_t + 1$ com o máximo original.

    -   Descontar a turma $t$ do cálculo do máximo. Não é preciso, porque $q_t + 1 \ge q_t$ sempre vale.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/algoritmos.md).

**Testes:** os 3 exemplos oficiais e $20000$ casos aleatórios com $N \le 12$, contra uma recontagem de todas as turmas para cada escolha. Sem envio ao juiz.
