---
title: "Bank Accounts"
description: "Editorial em português de Bank Accounts, do AtCoder Beginner Contest 481."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Bank Accounts

<!-- editorial:abc481/c -->

## Enunciado resumido

Um banco começa sem contas. Chegam $Q$ clientes, um de cada vez, e cada um diz um nome $s$. Se já existe uma conta com esse nome, imprima o número dela. Se não existe, abra uma conta com o nome $s$ e imprima o número novo, que é o menor inteiro positivo ainda sem uso.

**Limites:** $1 \le Q \le 2 \cdot 10^5$; cada nome tem de $1$ a $10$ letras minúsculas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As contas nunca são fechadas. Se já existem $c$ contas, quais números estão em uso?

??? dica "Dica 2"

    Que estrutura responde rápido se um nome já apareceu e qual é o número dele?

## Solução

**O número novo.** Nenhuma conta é fechada, então os números em uso são sempre $1, 2, \ldots, c$, sem buracos. O menor livre é $c + 1$. Não é preciso procurar.

**Encontrar o nome.** Guardamos um `map` que leva cada nome ao número da conta. A quantidade de contas é o próprio tamanho dele. Para cada cliente, se o nome não está no `map`, nós o inserimos com o número $c + 1$. Depois, imprimimos o número guardado.

**Por que a ideia ingênua falha.** Guardar os nomes em um vetor e percorrê-lo a cada cliente custa até $Q^2 / 2 = 2 \cdot 10^{10}$ comparações quando todos os nomes são diferentes.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | Cliente | O que acontece | Saída |
    |---|---|---|
    | pumpkin | conta nova | 1 |
    | hobak | conta nova | 2 |
    | pompoen | conta nova | 3 |
    | hobak | já existe | 2 |
    | pumpkin | já existe | 1 |
    | boga | conta nova | 4 |
    | boga | já existe | 4 |
    | hobak | já existe | 2 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{Q \log Q}$

**Memória:** $\bigO{Q}$

</div>

Cada comparação de nomes olha no máximo $10$ letras, e tratamos esse custo como constante.

## Código

```cpp title="Bank Accounts"
--8<-- "editoriais/abc481/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Consultar `id[s]` para saber se o nome existe. Os colchetes *criam* a entrada com valor $0$, e o tamanho do `map` muda. Use `count` ou `find`.

    -   Escrever `id[s] = id.size() + 1`. A partir do C++17, o lado direito é calculado primeiro e a conta está certa. Antes disso, a ordem não era garantida, e o número podia sair com uma unidade a mais. A variável `novo` evita a dúvida.

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md).

**Testes:** os 2 exemplos oficiais, 3000 casos aleatórios com $Q \le 30$ contra a busca linear e um caso com $2 \cdot 10^5$ nomes diferentes. Sem envio ao juiz.
