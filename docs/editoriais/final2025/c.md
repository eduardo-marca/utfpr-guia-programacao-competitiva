---
title: "Clean Streets"
description: "Editorial em português de Clean Streets, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Clean Streets

<!-- editorial:final2025/c -->

## Enunciado resumido

É preciso limpar $S$ ruas em até $K$ horas. O faxineiro $i$ leva $H_i$ horas por rua e aceita de $L_i$ a $U_i$ por rua. Escolha quem contratar, quantas ruas dar a cada um e quanto pagar, de modo que o valor *por hora* seja o mesmo para todos os contratados. Eles trabalham em paralelo. Qual é o menor gasto, como fração irredutível? **Limites:** $N, S, H_i \le 10^5$; $K \le 10^9$; $L_i, U_i \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Fixe o valor por hora. Quem pode ser contratado, e a quem você daria as ruas para gastar menos horas?

??? dica "Dica 2"

    Com o grupo fixo, até onde dá para abaixar o valor por hora? Quantos valores vale a pena testar?

??? dica "Dica 3"

    Aumentando o valor por hora, os faxineiros entram e saem. Que estrutura acha depressa os mais rápidos que somam $S$ ruas?

## Solução

**Fixe o valor por hora $r$.** O gasto é $r$ vezes o total de horas trabalhadas. O faxineiro $i$ está disponível se $L_i / H_i \le r \le U_i / H_i$, e limpa até $\floor{K / H_i}$ ruas. Para gastar menos horas, dê as ruas aos mais rápidos, enchendo cada um até o limite.

**Quais $r$ testar?** Com o grupo e a divisão fixos, o melhor é abaixar $r$ até o maior $L_i / H_i$ dos contratados. Então só interessam os $N$ valores $L_i / H_i$.

**Varredura.** Ordene os eventos por $r$: o faxineiro entra em $L_i / H_i$ e sai logo *depois* de $U_i / H_i$. Em cada $r$ candidato, depois de todas as entradas daquele valor, faça a consulta.

**A consulta.** Uma Fenwick indexada por $H$ guarda a capacidade e a capacidade vezes $H$. Descer por ela acha, em $\bigO{\log H}$, até que velocidade os $S$ serviços vão, e a parte que sobra é paga no próximo $H$.

**Frações.** Compare sempre por multiplicação cruzada. O total de horas chega a $10^{10}$; vezes $L \le 100$ e um denominador de até $10^5$, são $10^{17}$: cabe em `long long`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log (N + H)}$

**Memória:** $\bigO{N + H}$

</div>

## Código

```cpp title="Clean Streets"
--8<-- "editoriais/final2025/c.cpp"
```

**No guia:** Seções [5.4](../../05-estruturas-de-dados/fenwick.md) e [16.2](../../16-topicos-adicionais/offline.md).
