// Soma de pisos (floor sum): soma de floor((a i + b) / m) para i de 0 a
// n - 1. n >= 0, m >= 1; a e b podem ser negativos. O(log m), pelos
// mesmos passos do algoritmo de Euclides. Com n, m, |a|, |b| <= 1e9, só
// falta conferir se a resposta (até |a| n^2 / 2m + n |b| / m) cabe em ll.
ll soma_pisos(ll n, ll m, ll a, ll b) {
    ll s = 0, sinal = 1;
    while (n > 0) {
        ll qa = a / m - (a % m < 0), qb = b / m - (b % m < 0);
        s += sinal * (n * (n - 1) / 2 * qa + n * qb);   // parte inteira
        a -= qa * m, b -= qb * m;                       // 0 <= a, b < m
        ll h = (a * (n - 1) + b) / m;                   // maior altura
        if (h == 0) break;
        s += sinal * (n - 1) * h;    // retângulo menos os pontos acima
        sinal = -sinal;              // da reta, contados linha por linha
        ll nb = m - b - 1;
        n = h, b = nb, swap(a, m);
    }
    return s;
}

// Pontos inteiros (x, y), x, y >= 0, com a x + b y <= c (a, b >= 1).
ll pontos_triangulo(ll a, ll b, ll c) {
    if (c < 0) return 0;
    ll n = c / a + 1;                // x de 0 a c / a, lidos ao contrário
    return n + soma_pisos(n, b, a, c % a);
}

// Quantos i em [0, n) têm (a i + b) mod m <= r, com 0 <= r < m.
ll restos_ate(ll n, ll m, ll a, ll b, ll r) {
    return soma_pisos(n, m, a, b + m) - soma_pisos(n, m, a, b + m - r - 1);
}
