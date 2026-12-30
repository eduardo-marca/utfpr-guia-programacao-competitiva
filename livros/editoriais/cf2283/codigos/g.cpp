#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<int> k(n), entram(n, 0);  // entram[v]: máscara dos u com u -> v
    for (int& x : k) cin >> x;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        entram[v - 1] |= 1 << (u - 1);
    }

    // f[M]: vértices com valor >= x após um segundo, se antes eram os de M.
    vector<int> f(1 << n, 0);
    for (int v = 0; v < n; v++) {
        int minimo = __builtin_popcount(entram[v]) - k[v] + 1;
        for (int M = 0; M < 1 << n; M++)
            if (__builtin_popcount(M & entram[v]) >= minimo) f[M] |= 1 << v;
    }

    // Em cada consulta, ordem[i] é o vértice do i-ésimo maior valor, e
    // mascara[i] começa como o conjunto dos i + 1 maiores.
    vector<ll> t(q);
    vector<int> a(q * n), ordem(q * n), mascara(q * n);
    for (int c = 0; c < q; c++) {
        cin >> t[c];
        int* val = &a[c * n];
        int* ord = &ordem[c * n];
        for (int v = 0; v < n; v++) cin >> val[v], ord[v] = v;
        sort(ord, ord + n, [&](int u, int v) { return val[u] > val[v]; });
        int M = 0;
        for (int i = 0; i < n; i++) mascara[c * n + i] = M |= 1 << ord[i];
    }

    // Na rodada b, f avança 2^b segundos de uma vez.
    vector<int> g(1 << n);
    for (int b = 0; b < 60; b++) {
        for (int c = 0; c < q; c++)
            if (t[c] >> b & 1)
                for (int i = 0; i < n; i++)
                    mascara[c * n + i] = f[mascara[c * n + i]];
        for (int M = 0; M < 1 << n; M++) g[M] = f[f[M]];
        swap(f, g);
    }

    // O valor final de v é o do primeiro i cuja máscara contém v.
    vector<int> resp(n);
    for (int c = 0; c < q; c++) {
        int vistos = 0;
        for (int i = 0; i < n; i++) {
            int novos = mascara[c * n + i] & ~vistos;
            for (int v = 0; v < n; v++)
                if (novos >> v & 1) resp[v] = a[c * n + ordem[c * n + i]];
            vistos |= novos;
        }
        for (int v = 0; v < n; v++) cout << resp[v] << " \n"[v == n - 1];
    }
}
