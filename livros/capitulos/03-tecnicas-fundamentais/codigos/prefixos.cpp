// Somas de prefixo (1D e 2D), vetor de diferenças e contagem de subvetores.
// Índices a partir de 0; intervalos inclusivos.

// Soma de a[l..r] em O(1), após pré-processamento O(n).
struct Prefixo1D {
    vll p;  // p[i] = a[0] + a[1] + ... + a[i-1];  p[0] = 0
    Prefixo1D(const vll& a) : p(sz(a) + 1, 0) {
        for (int i = 0; i < sz(a); i++) p[i + 1] = p[i] + a[i];
    }
    ll soma(int l, int r) { return p[r + 1] - p[l]; }
};

// Soma do retângulo de (x1, y1) a (x2, y2) em O(1), após O(n m).
struct Prefixo2D {
    vector<vll> p;  // p[i][j] = soma do retângulo de (0,0) a (i-1, j-1)
    Prefixo2D(const vector<vll>& a) {
        int n = sz(a), m = n ? sz(a[0]) : 0;
        p.assign(n + 1, vll(m + 1, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                p[i + 1][j + 1] = a[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
    }
    ll soma(int x1, int y1, int x2, int y2) {
        return p[x2 + 1][y2 + 1] - p[x1][y2 + 1] - p[x2 + 1][y1] + p[x1][y1];
    }
};

// Vetor de diferenças: muitas operações "a[l..r] += v" em O(1) cada;
// depois reconstrói o vetor (que começa zerado) em O(n).
struct Diferencas {
    vll d;
    Diferencas(int n) : d(n + 1, 0) {}
    void somar(int l, int r, ll v) { d[l] += v, d[r + 1] -= v; }
    vll construir() {
        vll a(sz(d) - 1);
        ll s = 0;
        for (int i = 0; i < sz(a); i++) a[i] = (s += d[i]);
        return a;
    }
};

// Quantos subvetores têm soma exatamente x (valores quaisquer). O(n log n).
// Um subvetor a[l..r] tem soma x quando p[r+1] - p[l] == x.
ll contar_soma_x(const vll& a, ll x) {
    map<ll, ll> vistos;  // quantas vezes cada soma de prefixo já apareceu
    vistos[0] = 1;
    ll s = 0, total = 0;
    for (ll v : a) {
        s += v;
        auto it = vistos.find(s - x);
        if (it != vistos.end()) total += it->second;
        vistos[s]++;
    }
    return total;
}
