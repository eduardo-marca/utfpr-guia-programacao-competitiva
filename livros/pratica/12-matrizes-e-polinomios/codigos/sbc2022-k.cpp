// SBC 2022 K (Kalel, o Sapo Saltador): caminhos até a pedra N com energia
// no máximo K. A recorrência f(n) = soma c[j] f(n-j) tem polinômios na
// energia (truncados em y^K) como coeficientes. O(d^2 K^2 log N), d = 10.
// Cole aqui a recorrência linear da apostila (recorrencia.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/recorrencia.cpp"

struct Pol {                             // a[e]: caminhos com energia e
    static const int MAXK = 401;
    static const ll MOD = 1000000000;
    array<ll, MAXK> a{};
    Pol operator+(const Pol& o) const {
        Pol r;
        for (int i = 0; i < MAXK; i++) {
            r.a[i] = a[i] + o.a[i];
            if (r.a[i] >= MOD) r.a[i] -= MOD;
        }
        return r;
    }
    Pol operator*(const Pol& o) const {
        const ll LIM = 8 * MOD * MOD;    // reduz só quando passa de 8e18
        Pol r;
        for (int i = 0; i < MAXK; i++) {
            if (!a[i]) continue;
            for (int j = 0; i + j < MAXK; j++) {
                r.a[i + j] += a[i] * o.a[j];
                if (r.a[i + j] >= LIM) r.a[i + j] -= LIM;
            }
        }
        for (ll& x : r.a) x %= MOD;
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int D = 10;                    // maior salto
    int n, m, k;
    cin >> n >> m >> k;
    vector<Pol> c(D), f(D);
    while (m--) {
        int d, p;
        cin >> d >> p;
        c[d - 1].a[p]++;                 // salto d, energia p
    }
    Pol um;
    um.a[0] = 1;
    f[0] = um;                           // f[i]: da pedra 1 à pedra 1 + i
    for (int i = 1; i < D; i++)
        for (int d = 1; d <= i; d++) f[i] = f[i] + f[i - d] * c[d - 1];
    Pol r = termo(c, f, n - 1, um);
    ll s = 0;
    for (int e = 0; e <= k; e++) s += r.a[e];
    cout << s % Pol::MOD << '\n';
}
