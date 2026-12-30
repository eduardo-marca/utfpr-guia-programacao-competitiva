// Union-Find (DSU): conjuntos disjuntos com união e busca do representante.
// Compressão de caminho + união por tamanho: O(alfa(n)) amortizado por
// operação (praticamente constante). Elementos 0..n-1.
struct DSU {
    vi pai, tam;
    int componentes;
    DSU(int n) : pai(n), tam(n, 1), componentes(n) {
        iota(all(pai), 0);
    }
    int find(int x) {               // representante do conjunto de x
        return pai[x] == x ? x : pai[x] = find(pai[x]);
    }
    bool unir(int a, int b) {       // false se já estavam juntos
        a = find(a), b = find(b);
        if (a == b) return false;
        if (tam[a] < tam[b]) swap(a, b);
        pai[b] = a;                 // a árvore menor fica embaixo
        tam[a] += tam[b];
        componentes--;
        return true;
    }
    bool mesmo(int a, int b) { return find(a) == find(b); }
    int tamanho(int x) { return tam[find(x)]; }
};
