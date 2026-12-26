# Juízes online e vereditos

<!-- apostila:inicio -->

Um **juiz automático** compila o programa enviado, executa-o com cada caso de teste (entradas secretas preparadas pelos autores do problema) e compara a saída produzida com a saída correta. Na Maratona, o sistema usado é o **BOCA**; nos sites de treino, cada site tem o seu. A resposta do juiz é um **veredito**:

| **Veredito** | **Significado e causas comuns** |
|---|---|
| **AC** (*Accepted*) | Correto em todos os testes. |
| **WA** (*Wrong Answer*) | Saída diferente da esperada em algum teste. Causas: algoritmo errado, caso de borda esquecido, *overflow*, formato de saída diferente, precisão de ponto flutuante. |
| **TLE** (*Time Limit Exceeded*) | O programa passou do limite de tempo. Causas: algoritmo com complexidade alta demais, laço infinito, entrada e saída lentas. |
| **MLE** (*Memory Limit Exceeded*) | O programa usou memória demais. Causas: vetores ou matrizes grandes demais, recursão profunda guardando muito estado. |
| **RE** (*Runtime Error*) | O programa terminou com erro. Causas: acesso fora dos limites de um vetor, divisão por zero, pilha estourada por recursão profunda, `main` retornando valor diferente de zero. |
| **CE** (*Compilation Error*) | O código não compilou. Causas: erro de sintaxe, recurso de uma versão mais nova da linguagem, arquivo errado enviado. |
| **PE** (*Presentation Error*) | Resposta certa com formatação diferente (espaços, quebras de linha). Muitos juízes não usam esse veredito e o tratam como **WA**. |

Os testes costumam ser executados em ordem, e o juiz para no primeiro que falha. Por isso um **TLE** não garante que as respostas estavam corretas, e um **WA** pode esconder um **TLE** em testes posteriores.

!!! cuidado "Cuidado"

    Imprima **exatamente** o que o enunciado pede: nada de mensagens como `"Digite um número:"`, nem espaços ou linhas a mais. O juiz compara a saída automaticamente.

<!-- apostila:fim -->

## Exemplos e detalhes

### Sites de prática

Os principais sites de prática para programação competitiva incluem:

- [Codeforces](https://codeforces.com/) (Principal plataforma de programação competitiva do mundo).
- [AtCoder](https://atcoder.jp/) (Principal plataforma de competições para iniciantes).
- [LeetCode](https://leetcode.com/) (Principal plataforma de entrevistas técnicas, mas também tem competições regulares).
- [CSES](https://cses.fi/)
- [CodeChef](https://www.codechef.com/)
- [USACO](http://www.usaco.org/)
- [SPOJ](https://www.spoj.com/)

!!! dica "Dica"
    O AtCoder realiza competições para inciantes semanalmente, normalmente aos sábados 9h (horário de Brasília), e é uma ótima maneira de começar a competir.
