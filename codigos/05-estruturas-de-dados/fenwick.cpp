// Árvore de Fenwick (BIT): soma de prefixo com atualização pontual.
// Interface com índices a partir de 0; internamente usa 1..n.
// add e soma em O(log n); construção O(n log n).
struct Fenwick {
    int n;
    vll t;
    Fenwick(int n) : n(n), t(n + 1, 0) {}
    void add(int i, ll v) {             // a[i] += v
        for (i++; i <= n; i += i & -i) t[i] += v;
    }
    ll soma(int i) {                    // a[0] + ... + a[i-1]
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    ll soma(int l, int r) { return soma(r + 1) - soma(l); }  // a[l..r]
    // Menor i com a[0] + ... + a[i] >= k (valores não negativos);
    // devolve n se não existir. O(log n).
    int lower_bound(ll k) {
        int pos = 0;
        for (int pw = 1 << __lg(max(n, 1)); pw > 0; pw >>= 1)
            if (pos + pw <= n && t[pos + pw] < k) pos += pw, k -= t[pos];
        return pos;                     // já convertido para índice 0
    }
};
