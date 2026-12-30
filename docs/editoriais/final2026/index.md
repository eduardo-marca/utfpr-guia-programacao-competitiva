---
title: "Final Brasileira de 2026"
description: "Editoriais em português dos problemas da Final Brasileira de 2026, da Maratona SBC."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Final Brasileira de 2026

!!! cuidado "Faça a prova antes de ler"

    Reúna a equipe e marque cinco horas. A ordem da lista e o texto abaixo dela já dão pistas.

Os problemas estão do mais resolvido para o menos resolvido. O número é o de equipes brasileiras que resolveram cada um durante a prova. A Final Brasileira usa a prova do Regional Latino-Americano do ICPC, com enunciados em inglês.

<!-- editorial:final2026 -->

**Ordem de ataque.** G, D, J e F são a abertura, e todos saem em poucas linhas. J é o que mais tira tempo, por causa dos casos pequenos. Depois vêm três problemas médios de assuntos clássicos, bons para dividir entre os três: L é DP em árvore, B é contagem de inversões e C é contagem com binomial. Quem fez esses sete ficou acima da metade das equipes brasileiras. E é um guloso curto que pede uma prova no papel antes. H é direto para quem tem a *segment tree* persistente no caderno. A é uma ideia só, e uma força bruta em filas pequenas mostra que duas cores bastam. I junta duas ferramentas do caderno. M e K ficam para o fim: o código de M é mínimo, mas a ideia é difícil, e K exige muito cuidado com os ciclos.

### E o caderno de consulta?

Comparamos a tabela das oito provas com o caderno compacto. Os algoritmos prontos que se repetiram já estão nele: DSU, Fenwick, Dijkstra, trilha euleriana, emparelhamento, LCA, Li Chao tree, binomiais, Möbius e SOS. No emparelhamento, o Kuhn do caderno também passa nos testes oficiais do problema D da Final de 2024, em que usamos Hopcroft-Karp. Ficaram de fora algumas técnicas curtas, para saber de cor: Floyd-Warshall, *rerooting*, blocos de raiz e `bitset`.
