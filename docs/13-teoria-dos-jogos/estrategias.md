# Estratégias de simetria e emparelhamento

<!-- apostila:inicio -->

Algumas provas de que um jogador vence não calculam nada: elas mostram uma estratégia. Duas ideias aparecem com frequência.

**Espelhamento (simetria).** Se o segundo jogador consegue sempre responder com a jogada “simétrica” à do primeiro, a posição volta a ser simétrica depois de cada par de jogadas, e o segundo nunca fica sem resposta. Exemplos:

-   Nim com duas pilhas iguais: repita a jogada do adversário na outra pilha (é o caso XOR zero com duas pilhas).

-   Moedas numa mesa redonda: o primeiro jogador põe uma moeda exatamente no centro e depois copia cada jogada do adversário refletida pelo centro. O primeiro vence.

-   Kayles ([Seção 13.5.1](classicos.md#octais)): numa fila de $n$ pinos, em que cada jogada derruba um pino ou dois vizinhos, o primeiro derruba o meio (1 ou 2 pinos, conforme a paridade), separando duas metades iguais, e espelha. O primeiro sempre vence.

**Roubo de estratégia.** Às vezes dá para provar que o primeiro jogador vence sem saber *como*. No *Chomp* (tabuleiro retangular de chocolate; cada jogada come uma casa e todas acima e à direita dela; quem come a casa do canto inferior esquerdo perde), suponha que o segundo jogador tenha uma estratégia vencedora. O primeiro come só a casa do canto superior direito; o segundo responde com sua jogada vencedora. Mas essa jogada já estava disponível no início (ela também remove o canto superior direito), então o primeiro poderia tê-la feito antes e “roubado” a estratégia: contradição. Logo o primeiro vence em todo tabuleiro maior que $1 \times 1$ (a [Seção 13.5.5](classicos.md#chomp) mostra como achar a jogada).

!!! dica "Dica"

    Em problemas de prova, a resposta desses jogos costuma ser uma fórmula simples (“o primeiro sempre vence”, “depende da paridade”). Escreva uma força bruta ([Código 13.1](imparciais.md#cod-posicoes)) para tamanhos pequenos, imprima a tabela e procure o padrão; o argumento de simetria serve para confirmar.

<!-- apostila:fim -->
