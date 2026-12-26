// Nó para a SegIt (segtree-iterativa.cpp): tamanho da maior subsequência
// balanceada de parênteses em s[l..r) = 2 * s.query(l, r).pares.
// Tirando os pares casados, um trecho vira ")))...(((": basta guardar
// quantos ')' sobram à esquerda e quantos '(' sobram à direita.
struct NoPar { int pares = 0, abre = 0, fecha = 0; };
NoPar folha_par(char c) {
    return c == '(' ? NoPar{0, 1, 0} : NoPar{0, 0, 1};
}
NoPar junta(const NoPar& a, const NoPar& b) {
    int k = min(a.abre, b.fecha);          // '(' de a casam com ')' de b
    return {a.pares + b.pares + k, a.abre + b.abre - k,
            a.fecha + b.fecha - k};
}
