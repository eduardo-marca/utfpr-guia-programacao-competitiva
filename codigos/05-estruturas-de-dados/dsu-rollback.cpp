// DSU com rollback: uniões podem ser desfeitas na ordem inversa.
// União por tamanho SEM compressão de caminho: find O(log n).
// t = d.momento(); ... uniões ...; d.desfaz(t) volta ao estado t.
struct DSURollback {
    vi pai, tam;
    int componentes;
    vector<pii> hist;               // {filho pendurado, raiz que o recebeu}
    DSURollback(int n) : pai(n), tam(n, 1), componentes(n) {
        iota(all(pai), 0);
    }
    int find(int x) {
        while (pai[x] != x) x = pai[x];
        return x;
    }
    bool unir(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (tam[a] < tam[b]) swap(a, b);
        pai[b] = a, tam[a] += tam[b], componentes--;
        hist.push_back({b, a});
        return true;
    }
    int momento() { return sz(hist); }
    void desfaz(int t) {            // desfaz as uniões feitas depois de t
        while (sz(hist) > t) {
            auto [b, a] = hist.back();
            hist.pop_back();
            pai[b] = b, tam[a] -= tam[b], componentes++;
        }
    }
};
