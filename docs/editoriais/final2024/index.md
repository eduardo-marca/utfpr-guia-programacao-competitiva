---
title: "Final Brasileira de 2024"
description: "Editoriais em português dos problemas da Final Brasileira de 2024, da Maratona SBC."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Final Brasileira de 2024

!!! cuidado "Faça a prova antes de ler"

    Reúna a equipe e marque cinco horas. A ordem da lista e o texto abaixo dela já dão pistas.

Os problemas estão do mais resolvido para o menos resolvido. O número é o de equipes brasileiras que resolveram cada um durante a prova. A Final Brasileira usa a prova do Regional Latino-Americano do ICPC, com enunciados em inglês.

<!-- editorial:final2024 -->

**Ordem de ataque.** A é imediato. F, J e K vêm em seguida, e os três têm uma armadilha: as pontas da fila, os radianos e o caso $K = 2$. Dos três, F e K tiveram mais de mil envios cada um, com cerca de um aceito a cada quatro ou cinco. Uma força bruta de dez linhas economiza essas penalidades. Depois do degrau, G é o mais direto para quem tem o *rerooting* e o LCA prontos: a ideia é natural, e o trabalho está no código. E tem solução curta, mas exige achar o estado certo. D, L, I e H são para as duas últimas horas. B é o contrário deles: ninguém resolveu, e o código tem uma DFS só. Se um problema difícil parece não ter por onde pegar, desenhem a árvore de DFS. O C, também sem aceitos, começa com uma ideia simples: testar todos os cortes do trecho. O trabalho está em descobrir que poucos cortes interessam.
