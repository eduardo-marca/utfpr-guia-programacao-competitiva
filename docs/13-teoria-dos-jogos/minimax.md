# Jogos de soma zero e minimax

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Minimax ou Grundy?

| Objetivo e regra | Técnica principal |
|---|---|
| Última jogada vence, movimentos idênticos | `P/N`, Grundy ou Sprague–Grundy |
| Última jogada perde | Análise misère específica |
| Pontos acumulados | Diferença de pontuação / minimax |
| Jogadores têm movimentos diferentes | Minimax ou DP por turno |
| Há sorte ou informação oculta | Probabilidade, expectativa ou outra modelagem |

!!! dica "Mude a perspectiva no turno"
    Definir o estado como "vantagem do jogador que vai jogar" torna a transição simétrica: cada escolha soma o ganho imediato e subtrai a vantagem que o adversário obterá depois.
