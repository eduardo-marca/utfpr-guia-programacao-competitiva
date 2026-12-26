# Problemas interativos

<!-- apostila:inicio -->

Num **problema interativo**, a entrada não está pronta desde o início: o programa faz perguntas, e um programa do juiz (o *interator*) responde de acordo com a pergunta. O enunciado limita o número de perguntas, e o objetivo é descobrir algo escondido dentro desse limite.

**Flush.** A saída padrão do C++ fica num *buffer* e só é enviada quando ele enche. Se a pergunta ficar no buffer, o interator não a recebe, não responde, e o programa espera para sempre: o veredito é **TLE** ou *Idleness Limit Exceeded*. Depois de *cada* pergunta, esvazie o buffer: `cout << endl` (que faz o flush) ou `cout.flush()`; em C, `fflush(stdout)`. O `cin.tie(0)` do template não atrapalha, desde que o flush seja explícito.

!!! ideia "Ideia principal"

    A maioria dos problemas interativos é uma busca: cada resposta corta o espaço de possibilidades. Com respostas de $k$ resultados possíveis e $N$ candidatos, são necessárias pelo menos $\log_k N$ perguntas; o limite do enunciado costuma indicar qual estratégia se espera ($\lceil \log_2 n \rceil$ sugere busca binária; $n + \log n$, uma varredura seguida de uma busca).

<a id="cod-adivinha" class="ancora"></a>

```cpp title="Código 16.1 · Problema interativo: adivinhar um número por busca binária"
--8<-- "16-topicos-adicionais/adivinha.cpp"
```

**Adaptatividade.** Em alguns problemas, o interator é *adaptativo*: ele não fixa a resposta no início, mas escolhe as respostas de modo a ser consistente com o que já disse e a prejudicar o programa. A estratégia precisa funcionar no pior caso; estratégias aleatorizadas que funcionam “em média” podem falhar.

**Testando localmente.** Escreva um interator simples (que lê as perguntas, responde e confere a resposta final) e ligue os dois programas com um pipe nomeado: a saída de um é a entrada do outro.

<a id="cod-interagir" class="ancora"></a>

```bash title="Código 16.2 · Liga solução e interator para testes locais"
--8<-- "16-topicos-adicionais/interagir.sh"
```

!!! cuidado "Cuidado"

    -   Esqueceu o flush? **TLE**. Leu a resposta errada (por exemplo, $-1$ indicando pergunta inválida) e continuou? Saia imediatamente ao receber um valor de erro.

    -   Mensagens de depuração vão para `cerr`, nunca para `cout`: o interator leria a mensagem como uma pergunta.

    -   Conte as perguntas no pior caso, incluindo as feitas para “conferir” a resposta.

<!-- apostila:fim -->
