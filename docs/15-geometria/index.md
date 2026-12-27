# Geometria Computacional

<!-- apostila:inicio -->

Geometria computacional tem fama de ser traiçoeira em maratonas: as ideias costumam ser simples, mas os casos especiais (pontos colineares, segmentos que se tocam nas pontas, polígonos degenerados) e os erros de precisão derrubam muitas soluções. A receita para evitar isso é ter um pequeno conjunto de primitivas *testadas* e montar tudo a partir delas, de preferência com contas exatas em inteiros.

Este capítulo trata apenas do plano. Começamos pela precisão numérica, definimos o *struct* de ponto com os produtos escalar e vetorial e o teste de orientação, e construímos sobre eles retas e segmentos, polígonos (área, pontos inteiros, ponto em polígono) e o fecho convexo. As seções seguintes tratam de algoritmos mais avançados: rotating calipers, soma de Minkowski, par de pontos mais próximo, varreduras (interseção de segmentos, ordenação angular, união de retângulos), círculos (com o círculo mínimo envolvente) e interseção de semiplanos.

**Pré-requisitos:** vetores no plano (nível de ensino médio), ordenação ([Seção 3.2](../03-tecnicas-fundamentais/ordenacao.md)) e `__int128` ([Seção 2.2](../02-cpp-e-stl/tipos.md)) para coordenadas grandes.

<!-- apostila:fim -->
