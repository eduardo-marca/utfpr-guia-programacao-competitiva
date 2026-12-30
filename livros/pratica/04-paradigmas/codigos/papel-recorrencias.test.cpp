// Confere as tabelas do exercício de papel "papel-recorrencias".
int main() {
    auto T = [](ll a, ll e, ll c) {  // T(n) = a T(n/2) + n^e (+c), T(1) = 1
        vll t = {1};                  // t[k] = T(2^k)
        for (int k = 1; k <= 3; k++) {
            ll n = 1LL << k, f = c;
            if (e == 1) f = n;
            t.push_back(a * t[k - 1] + f);
        }
        return t;
    };
    assert((T(2, 1, 0) == vll{1, 4, 12, 32}));    // (a) n log n + n
    assert((T(1, 0, 1) == vll{1, 2, 3, 4}));      // (b) log n + 1
    assert((T(3, 1, 0) == vll{1, 5, 19, 65}));    // (c) 3^(k+1) - 2^(k+1)
    assert((T(4, 1, 0) == vll{1, 6, 28, 120}));   // (d) 2n^2 - n
    for (int k = 0; k <= 20; k++) {               // fórmulas fechadas
        ll n = 1LL << k, a = 1, c = 1, d = 1, p3 = 1;
        for (int j = 1; j <= k; j++) {
            ll m = 1LL << j;
            a = 2 * a + m, c = 3 * c + m, d = 4 * d + m, p3 *= 3;
        }
        assert(a == n * k + n && c == 3 * p3 - 2 * n && d == 2 * n * n - n);
    }
    assert(fabs(log2(3) - 1.585) < 1e-3);
}
