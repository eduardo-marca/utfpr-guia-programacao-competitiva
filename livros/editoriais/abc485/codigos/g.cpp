#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// Hash polinomial módulo 2^61 - 1.
struct Hash {
    static constexpr ull MOD = (1ULL << 61) - 1;
    vector<ull> h, pot;  // h[i]: hash dos i primeiros elementos

    static ull mult(ull a, ull b) {
        __uint128_t p = (__uint128_t)a * b;
        ull r = (ull)(p & MOD) + (ull)(p >> 61);
        return r >= MOD ? r - MOD : r;
    }
    static ull sub(ull a, ull b) { return a >= b ? a - b : a + MOD - b; }

    Hash(const vector<int>& a, ull base) : h(a.size() + 1), pot(a.size() + 1) {
        pot[0] = 1;
        for (size_t i = 0; i < a.size(); i++) {
            pot[i + 1] = mult(pot[i], base);
            h[i + 1] = (mult(h[i], base) + a[i]) % MOD;
        }
    }
    // Os trechos de tamanho tam que começam em i e em j são iguais?
    // É h[i+tam] - h[i] * pot == h[j+tam] - h[j] * pot, rearrumado.
    bool iguais(int i, int j, int tam) const {
        return sub(h[i + tam], h[j + tam]) ==
               mult(sub(h[i], h[j]), pot[tam]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    const Hash hash(a, rng() % (Hash::MOD - 2000000000) + 1000000001);

    long long total = 0;
    for (int len = 1; 2 * len <= n; len++) {
        // i é uma diferença se a[i] != a[i + len], com i + len < n.

        // Primeira diferença em [i, fim), ou fim se não houver.
        auto direita = [&](int i, int fim) {
            if (i >= fim) return fim;
            int lo = 0, hi = fim - i;  // maior trecho igual a partir de i
            while (lo < hi) {
                int meio = (lo + hi + 1) / 2;
                if (hash.iguais(i, i + len, meio)) lo = meio;
                else hi = meio - 1;
            }
            return i + lo;
        };
        // Última diferença em (ini, i], ou ini se não houver.
        auto esquerda = [&](int i, int ini) {
            if (i <= ini) return ini;
            int lo = 0, hi = i - ini;  // maior trecho igual que acaba em i
            while (lo < hi) {
                int meio = (lo + hi + 1) / 2;
                if (hash.iguais(i - meio + 1, i - meio + 1 + len, meio))
                    lo = meio;
                else hi = meio - 1;
            }
            return i - lo;
        };

        // Cada janela [x, x + len) contém exatamente um múltiplo p de len.
        for (int p = 0; p + len < n; p += len) {
            int fim = min(p + len, n - len), ini = max(p - len, -1);
            int r1 = direita(p, fim), r2 = direita(r1 + 1, fim);
            int l1 = esquerda(p - 1, ini), l2 = esquerda(l1 - 1, ini);
            // Só r1 na janela: x > l1, x > r1 - len e x <= r2 - len.
            total += max(0, r2 - len - max(l1, r1 - len));
            // Só l1 na janela: x > l2, x <= l1 e x <= r1 - len.
            total += max(0, min(l1, r1 - len) - l2);
        }
    }
    cout << total << '\n';
}
