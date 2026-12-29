#include <bits/stdc++.h>
using namespace std;

typedef complex<double> cd;

void fft(vector<cd>& a) {
    int n = a.size();
    // Raízes da unidade, calculadas uma a uma para não acumular erro.
    vector<cd> raiz(n / 2);
    for (int i = 0; i < n / 2; i++) raiz[i] = polar(1.0, 2 * acos(-1.0) * i / n);
    // Põe cada posição no lugar dado pelos seus bits invertidos.
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n / 2;
        for (; j & bit; bit /= 2) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int tam = 2; tam <= n; tam *= 2)
        for (int i = 0; i < n; i += tam)
            for (int j = 0; j < tam / 2; j++) {
                cd u = a[i + j], v = a[i + j + tam / 2] * raiz[n / tam * j];
                a[i + j] = u + v;
                a[i + j + tam / 2] = u - v;
            }
}

// c[k] = soma de a[i] * b[j] com i + j = k
vector<long long> multiplica(const vector<int>& a, const vector<int>& b) {
    int total = a.size() + b.size() - 1, n = 2;
    while (n < total) n *= 2;
    vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    fft(fa);
    fft(fb);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];
    fft(fa);
    // A volta é a mesma transformada, com as posições 1 a n - 1 invertidas.
    reverse(fa.begin() + 1, fa.end());
    vector<long long> c(total);
    for (int i = 0; i < total; i++) c[i] = llround(fa[i].real() / n);
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, n, m;
    cin >> k >> n >> m;
    // macas[p] e bananas[p]: quantas frutas têm peso p
    vector<int> macas(k + 1), bananas(k + 1);
    for (int i = 0; i < n; i++) {
        int p;
        cin >> p;
        macas[p]++;
    }
    for (int i = 0; i < m; i++) {
        int p;
        cin >> p;
        bananas[p]++;
    }
    vector<long long> pares = multiplica(macas, bananas);
    for (int w = 2; w <= 2 * k; w++) cout << pares[w] << ' ';
    cout << '\n';
}
