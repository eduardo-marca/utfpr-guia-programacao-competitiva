---
title: "Final Brasileira de 2025"
description: "Editoriais em português dos problemas da Final Brasileira de 2025, da Maratona SBC."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Final Brasileira de 2025

!!! cuidado "Faça a prova antes de ler"

    Reúna a equipe e marque cinco horas. A ordem da lista e o texto abaixo dela já dão pistas.

Os problemas estão do mais resolvido para o menos resolvido. O número é o de equipes brasileiras que resolveram cada um durante a prova. A Final Brasileira usa a prova do Regional Latino-Americano do ICPC, com enunciados em inglês.

<!-- editorial:final2025 -->

**Ordem de ataque.** J e H são a abertura. F assusta pelo tamanho do número e se resolve com uma conta de erro. K, E e B são o miolo, e cada um pede uma pessoa diferente. E é o mais seguro: escrita a fórmula com $t$, o resto é uma *segment tree*. B tem código curtíssimo para quem troca a soma pela média. K é o mais perigoso da prova, com doze envios por aceito: não enviem sem força bruta. A é o teorema de Euler com casos de borda. C e L são longos, mas usam ferramentas do caderno. I pede uma ideia, e D, que ninguém resolveu, é acessível para quem conhece bem a função de Möbius.

**O que ficou de fora.** O G dá uma grade de até $300 \times 300$, em que cada célula tem uma capacidade que muda com o tempo, $C + t R$, e alguns cabos entre vizinhas. Pede o maior fluxo entre dois cantos opostos, no melhor instante inteiro de $0$ a $K$. A ideia:

-   o fluxo máximo é o corte mínimo, aqui um corte de *células*. Para cada corte fixo, a capacidade é uma função linear de $t$, e o mínimo de funções lineares é **côncavo**: dá para fazer busca binária no melhor $t$, olhando a inclinação do corte encontrado;

-   para um $t$ fixo, a grade é um grafo planar. Um corte é um caminho de células, de um lado da borda ao outro, que passa de uma célula a outra quando elas tocam a mesma face. O corte mínimo vira um caminho mínimo, que o Dijkstra acha em $90\,000$ células;

-   onde falta um cabo, as faces dos dois lados se juntam, e uma DSU cuida disso.
