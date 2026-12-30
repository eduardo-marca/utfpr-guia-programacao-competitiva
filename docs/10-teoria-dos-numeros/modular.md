# Aritmética modular

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Armadilhas com inversos

- `inverse(0)` não existe em nenhum módulo maior que 1.
- Se `gcd(a,m)>1`, não tente "dividir" uma congruência por `a`; primeiro reduza pelo MDC, como em [Equações Inteiras](euclides-estendido.md).
- Sob módulo primo `p`, `fact[n]` não tem inverso quando `n ≥ p`, pois contém um fator `p`.
- Um resultado modular deve ser normalizado após subtrações.

Sistemas com várias divisões ou condições de restos levam naturalmente ao [Teorema Chinês do Resto](crt.md).
