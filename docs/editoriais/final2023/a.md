---
title: "Analyzing Contracts"
description: "Editorial em português de Analyzing Contracts, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Analyzing Contracts

<!-- editorial:final2023/a -->

## Enunciado resumido

Fornecedores têm dia inicial $S_i$ crescente e preço $P_i$ decrescente. Clientes $(E, R)$ chegam ao longo do tempo. Cada consulta pede, para um fornecedor, o maior $(R - P_i)(E - S_i + 1)$ entre os clientes já presentes, ou zero. **Limites:** $N, Q \le 2 \cdot 10^5$ e valores até $10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Fixe dois clientes e varie o fornecedor. O que acontece com a diferença entre os dois lucros quando $i$ cresce?

??? dica "Dica 2"

    Se um cliente ultrapassa o outro no máximo uma vez, que estrutura guarda o melhor deles em cada posição, mesmo sem as funções serem retas?

??? dica "Dica 3"

    Quando os dois fatores são negativos, o produto fica positivo e engana. Em que intervalo de fornecedores cada cliente dá lucro de verdade?

## Solução

**Cada cliente é uma função de $i$.** A diferença entre os lucros de dois clientes, com o mesmo fornecedor, perde o termo $P_i S_i$:

$$
\mathrm{const} - P_i (E_1 - E_2) - S_i (R_1 - R_2) .
$$

**Cruzam no máximo uma vez.** Se $E_1 > E_2$ e $R_1 < R_2$, os dois termos crescem com $i$, porque $P$ diminui e $S$ aumenta. A diferença é monótona e muda de sinal uma vez. Se um cliente é maior nos dois valores, ele ganha sempre que os dois dão lucro. É só disso que a **Li Chao tree** precisa: as funções não têm de ser retas.

**O intervalo de cada cliente.** Com os dois fatores negativos, o produto fica positivo e errado. Insira o cliente só onde $S_i \le E$, que é um prefixo, e $P_i < R$, que é um sufixo: um intervalo, dividido em $\bigO{\log N}$ nós.

!!! cuidado "Cuidado"

    A *Convex Hull Trick* não se aplica direto: o termo $P_i S_i$ não depende do cliente, mas sobram *duas* variáveis do fornecedor na conta. E o lucro chega a $10^{18}$: cabe em 64 bits, sem folga para somas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q \log^2 N}$

**Memória:** $\bigO{N + Q}$

</div>

## Código

```cpp title="Analyzing Contracts"
--8<-- "editoriais/final2023/a.cpp"
```

**No guia:** [Seção 6.10](../../06-programacao-dinamica/otimizacoes.md).
