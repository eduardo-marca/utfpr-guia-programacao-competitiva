// Valor esperado com linearidade e variáveis indicadoras.

// (1) Máximo de n sorteios uniformes em 1..k (CSES Candy Lottery):
//     E[max] = sum_{x=1..k} P(max >= x) = sum_x (1 - ((x-1)/k)^n). O(k log n).
ld maximo_esperado(int n, int k) {
    ld e = 0;
    for (int x = 1; x <= k; x++) e += 1 - powl((ld)(x - 1) / k, n);
    return e;
}

// (2) Inversões esperadas (CSES Inversion Probability): x_i uniforme em
//     [1, r_i], independentes. Indicador por par i < j:
//     P(x_i > x_j) = (1 / (r_i r_j)) * sum_{a=1..r_i} min(a - 1, r_j). O(n^2).
ld inversoes_esperadas(const vll& r) {
    int n = sz(r);
    ld e = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            ll a = r[i], b = r[j];
            // sum_{t=0..a-1} min(t, b): até b cresce 1 a 1, depois fica em b
            ll m = min(a - 1, b);
            ll s = m * (m + 1) / 2 + (a - 1 - m) * b;
            e += (ld)s / ((ld)a * b);
        }
    return e;
}

// (3) Pontos fixos de uma permutação aleatória: por linearidade,
//     E = sum_i P(p_i = i) = n * (1/n) = 1, para todo n.
