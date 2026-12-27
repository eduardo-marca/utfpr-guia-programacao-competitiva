// Rotação de 45 graus: (x, y) -> (u, v) = (x + y, x - y). A distância de
// Manhattan vira a de Chebyshev (a maior das diferenças em u e em v), e o
// losango "distância <= D" vira um quadrado de lado 2D alinhado aos eixos.
// Atenção: u e v têm sempre a mesma paridade.
pll gira45(pll p) { return {p.first + p.second, p.first - p.second}; }
pll desgira45(pll q) {
    return {(q.first + q.second) / 2, (q.first - q.second) / 2};
}

// Maior distância de Manhattan entre dois dos pontos. O(n).
ll maior_manhattan(const vector<pll>& p) {
    ll u0 = LLONG_MAX, u1 = LLONG_MIN, v0 = u0, v1 = u1;
    for (pll q : p) {
        auto [u, v] = gira45(q);
        u0 = min(u0, u), u1 = max(u1, u), v0 = min(v0, v), v1 = max(v1, v);
    }
    return max(u1 - u0, v1 - v0);
}

// Menor D tal que algum ponto INTEIRO está à distância de Manhattan <= D
// de todos os pontos; devolve {D, ponto}. O(n).
pair<ll, pll> centro_manhattan(const vector<pll>& p) {
    ll u0 = LLONG_MAX, u1 = LLONG_MIN, v0 = u0, v1 = u1;
    for (pll q : p) {
        auto [u, v] = gira45(q);
        u0 = min(u0, u), u1 = max(u1, u), v0 = min(v0, v), v1 = max(v1, v);
    }
    for (ll D = (max(u1 - u0, v1 - v0) + 1) / 2;; D++)   // no máximo +1
        for (ll u = u1 - D; u <= min(u0 + D, u1 - D + 1); u++)
            for (ll v = v1 - D; v <= min(v0 + D, v1 - D + 1); v++)
                if ((u - v) % 2 == 0) return {D, desgira45({u, v})};
}
