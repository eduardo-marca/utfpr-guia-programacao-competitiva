#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    int n;
    cin >> n;
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i] >> b[i];

    // Com este tamanho, cada a[i] já tem soma(b) múltiplos: sempre basta.
    const ll limite = a.back() * accumulate(b.begin(), b.end(), 0LL);

    // Para cada subconjunto m: mmc dos a[i] e soma dos b[i].
    // Todo mmc maior que o limite vira limite + 1 (não tem múltiplos).
    const int total = 1 << n;
    vector<ll> mmc(total, 1), demanda(total, 0);
    for (int m = 1; m < total; m++) {
        int i = __builtin_ctz(m), resto = m & (m - 1);  // tira o bit i
        demanda[m] = demanda[resto] + b[i];
        ll fator = a[i] / gcd(a[i], mmc[resto]);
        mmc[m] = mmc[resto] > limite / fator ? limite + 1
                                             : mmc[resto] * fator;
    }

    // Condição de Hall: todo subconjunto m precisa de pelo menos
    // demanda[m] posições em 1..tam que sejam múltiplas de algum a[i].
    vector<ll> livres(total);
    auto serve = [&](ll tam) {
        for (int m = 0; m < total; m++) {
            livres[m] = tam / mmc[m];
            if (__builtin_popcount(m) % 2 == 1) livres[m] = -livres[m];
        }
        // Soma sobre subconjuntos. No fim, livres[m] é o número de
        // posições que não são múltiplas de nenhum a[i] de m.
        for (int i = 0; i < n; i++)
            for (int m = 0; m < total; m++)
                if (m >> i & 1) livres[m] += livres[m ^ (1 << i)];
        for (int m = 0; m < total; m++)
            if (tam - livres[m] < demanda[m]) return false;
        return true;
    };

    // Invariante: lo não serve, hi serve.
    ll lo = 0, hi = limite;
    while (hi - lo > 1) {
        ll meio = lo + (hi - lo) / 2;
        if (serve(meio)) hi = meio;
        else lo = meio;
    }
    cout << hi << '\n';
}
