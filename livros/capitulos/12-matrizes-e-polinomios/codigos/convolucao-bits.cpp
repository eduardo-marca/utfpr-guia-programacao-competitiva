// Convolução XOR, AND e OR módulo MB: c[k] = soma de a[i] * b[j] com
// (i op j) = k. Tamanhos: a mesma potência de 2. O(n log n).
//   transforma(a, op, false): ida; depois, multiplique ponto a ponto
//   transforma(a, op, true): volta
// op: '^' (Walsh-Hadamard), '&' (supermáscaras) ou '|' (submáscaras).
const ll MB = 998244353;                // qualquer módulo ímpar serve

void transforma(vll& a, char op, bool volta) {
    int n = sz(a);
    for (int k = 1; k < n; k *= 2)      // um bit de cada vez
        for (int i = 0; i < n; i++) {
            if (i & k) continue;
            ll u = a[i], v = a[i | k];  // bit desligado, bit ligado
            if (op == '^') a[i] = (u + v) % MB, a[i | k] = (u - v + MB) % MB;
            if (op == '&') a[i] = (volta ? u - v + MB : u + v) % MB;
            if (op == '|') a[i | k] = (volta ? v - u + MB : u + v) % MB;
        }
    if (op == '^' && volta) {           // divide por n = 2^k
        ll inv = 1;
        for (int k = 1; k < n; k *= 2) inv = inv * ((MB + 1) / 2) % MB;
        for (ll& x : a) x = x * inv % MB;
    }
}
vll convolucao_bits(vll a, vll b, char op) {
    transforma(a, op, false), transforma(b, op, false);
    for (int i = 0; i < sz(a); i++) a[i] = a[i] * b[i] % MB;
    transforma(a, op, true);
    return a;
}
