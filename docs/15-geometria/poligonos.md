# Polígonos

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Número de enrolamento

Outra formulação soma `+1` quando uma aresta cruza o raio para cima à esquerda do ponto e `-1` quando cruza para baixo. O número de enrolamento é zero fora e não zero dentro. Ele é especialmente útil quando a orientação das bordas importa ou quando se trabalha com curvas orientadas.

Para um polígono simples, paridade e número de enrolamento concordam sobre estar dentro; ray casting costuma ser mais simples de implementar.

### Muitas consultas num polígono convexo

Para muitas consultas no mesmo polígono convexo, `O(n)` por ponto pode ser caro. Com vértices em ordem anti-horária e um vértice fixo `P₀`:

1. rejeite pontos fora do leque entre as arestas `P₀P₁` e `P₀P_{n-1}`;
2. faça busca binária para achar o setor triangular `P₀P_iP_{i+1}` que contém a direção da consulta;
3. teste se o ponto está nesse triângulo.

O pré-processamento é só garantir a orientação e escolher um vértice; cada consulta custa $O(\log n)$. A fronteira continua exigindo testes de segmento.

!!! cuidado "Ray casting supõe polígono simples"
    Em polígonos auto-intersectantes, "dentro" pode depender da regra de preenchimento escolhida (paridade ou winding number). Leia a definição do problema antes de aplicar este código.
