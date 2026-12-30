# Fecho convexo

<!-- animacao:fecho antes:cod-fecho -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### O que fazer depois do fecho

Com `h` vértices no hull, várias tarefas ficam menores:

- área e perímetro: percorra as `h` arestas;
- ponto em polígono convexo: consultas em $O(\log h)$;
- diâmetro (par mais distante): *rotating calipers* em $O(h)$;
- largura mínima e pares antipodais: também por calipers;
- soma de Minkowski de dois polígonos convexos: mescle as sequências de direções das arestas.

Para o diâmetro, avance um segundo ponteiro enquanto a área do paralelogramo aumenta. Cada ponteiro faz no máximo uma volta, por isso o algoritmo é linear após o hull.

### Casos de borda

- nenhum ponto: trate conforme a interface do problema;
- um ponto: o hull tem um vértice;
- todos colineares: com `<=0`, o resultado contém apenas os dois extremos;
- pontos repetidos: remova antes de construir;
- coordenadas grandes: calcule `cross` em `__int128`.

!!! dica "Hull não resolve par mais próximo"
    O par mais distante pertence ao hull, mas o par mais próximo pode estar completamente no interior. Não aplique convex hull a problemas de menor distância sem uma justificativa adicional.
