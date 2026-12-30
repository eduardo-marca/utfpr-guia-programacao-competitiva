// Decomposição em raiz quadrada: soma em intervalo e soma de v em
// intervalo, com blocos de tamanho B ~ sqrt(n). O(sqrt n) por operação.
// Cada bloco guarda a soma dos seus elementos e um "somar" pendente.
struct SqrtDecomp {
    int n, B;
    vll a, soma_bloco, pend;
    SqrtDecomp(const vll& v) : n(sz(v)), B(max(1, (int)sqrt(sz(v)))), a(v) {
        int nb = (n + B - 1) / B;
        soma_bloco.assign(nb, 0), pend.assign(nb, 0);
        for (int i = 0; i < n; i++) soma_bloco[i / B] += a[i];
    }
    void somar(int l, int r, ll v) {               // a[l..r] += v
        while (l <= r && l % B != 0) a[l] += v, soma_bloco[l / B] += v, l++;
        while (l + B - 1 <= r)                     // blocos inteiros
            pend[l / B] += v, soma_bloco[l / B] += v * B, l += B;
        while (l <= r) a[l] += v, soma_bloco[l / B] += v, l++;
    }
    ll soma(int l, int r) {                        // a[l..r]
        ll s = 0;
        while (l <= r && l % B != 0) s += a[l] + pend[l / B], l++;
        while (l + B - 1 <= r) s += soma_bloco[l / B], l += B;
        while (l <= r) s += a[l] + pend[l / B], l++;
        return s;
    }
};
