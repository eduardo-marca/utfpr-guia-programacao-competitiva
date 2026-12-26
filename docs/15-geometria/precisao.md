# Precisão numérica

<!-- apostila:inicio -->

**Prefira inteiros.** Se as coordenadas da entrada são inteiras, quase todas as perguntas básicas (orientação, interseção de segmentos, área, ponto em polígono) podem ser respondidas só com somas e multiplicações, sem nenhum erro. Cuidado apenas com o tamanho: com coordenadas até $10^9$, um produto vetorial tem até $\approx 4 \cdot 10^{18}$ e ainda cabe em `long long`; com coordenadas até $10^{18}$, use `__int128`.

**Ponto flutuante.** Quando a resposta não é inteira (interseção de retas, distâncias, rotações), use `long double`, que tem 64 bits de mantissa (cerca de 19 dígitos) contra 53 do `double`. Cada operação pode introduzir um erro relativo da ordem de $10^{-19}$, e esses erros se acumulam. Por isso, nunca compare dois números reais com `==`: use uma tolerância $\varepsilon$,

$$
a = b \iff |a - b| \le \varepsilon, \qquad
a < b \iff a < b - \varepsilon.
$$

A função `sgn` do [Código 15.1](vetores.md#cod-ponto) devolve o sinal de um número considerando $\varepsilon$: é ela que decide se três pontos são colineares.

!!! dica "Dica"

    -   Escolha $\varepsilon$ de acordo com a escala: com coordenadas até $10^4$ e `long double`, $10^{-9}$ é razoável. Com coordenadas grandes, os produtos são grandes e o erro absoluto também; considere normalizar ou usar tolerância relativa.

    -   Evite operações que perdem precisão: `sqrt`, `acos`, divisões. Compare distâncias pelos seus quadrados (inteiros!) e ângulos pelo produto vetorial.

    -   Imprima com precisão suficiente: `cout << fixed << setprecision(10)`. Cuidado com $-0{,}000000$: some $\varepsilon$ ou trate o zero antes de imprimir.

    -   Constante $\pi$: `acosl(-1)`.

<!-- apostila:fim -->

## Exemplos e detalhes

### Convenções que evitam erros

- use radianos em `sin`, `cos` e `atan2`;
- defina se fronteira conta como dentro antes de implementar localização de pontos;
- documente se um polígono vem em sentido horário ou anti-horário;
- compare distância ao quadrado quando a raiz não for necessária;
- normalize vetores somente depois de verificar que a norma não é zero.
