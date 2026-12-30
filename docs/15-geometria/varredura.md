# Algoritmos de varredura (sweep line)

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Receita da varredura

1. escolha uma direção de varredura, normalmente `x` crescente;
2. crie eventos de entrada, saída e consulta;
3. ordene eventos por coordenada e defina desempates;
4. mantenha uma estrutura ativa ordenada na outra coordenada;
5. prove quais objetos podem ser removidos sem afetar respostas futuras.

O último item é a parte essencial. A estrutura de dados só é correta se a prova mostrar que objetos removidos nunca mais podem ser relevantes.

### Outros usos

- união de retângulos: eventos de início/fim em `x` e segment tree de cobertura em `y`;
- contar cruzamentos entre segmentos horizontais e verticais: eventos em `x` e Fenwick tree sobre `y` comprimido;
- intervalos temporais: a mesma ideia sem geometria, com entradas, saídas e consultas;
- linha de visada e sobreposições: mantenha a ordem dos objetos ativos.

!!! cuidado "Comparador mutável em std::set"
    Em C++, não altere a coordenada global usada pelo comparador de um `std::set` enquanto elementos já estiverem no conjunto: isso viola a ordenação interna. Implemente eventos cuidadosamente ou use uma formulação que mantenha uma ordem fixa.
