// Isomorfismo de árvores. Vértices 0..n-1, sem recursão. Requer arvore.cpp.
//   hash_raiz(adj, r)[v]: hash da subárvore de v, com raiz r. O(n)
//   hash_livre(adj): hash da árvore sem raiz, pelo(s) centro(s). O(n)
//   hash_todas(adj)[v]: hash da árvore inteira com raiz em v. O(n)
//   ids_raiz(adj, r, ids): versão exata, sem hash. O(n log n); use o mesmo
//                          mapa ids em todas as árvores comparadas.
// Mesmo hash = isomorfas, com chance de erro desprezível.
#include "arvore.cpp"

const ull SEMENTE = chrono::steady_clock::now().time_since_epoch().count();
ull mistura(ull x) {                    // splitmix64, com semente aleatória
    x += SEMENTE + 0x9e3779b97f4a7c15;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
}

vector<ull> hash_raiz(const vector<vi>& adj, int r) {
    Arvore a(adj, r);
    vector<ull> h(a.n, 1);              // h[v] = 1 + soma mistura(h[filho])
    for (int i = a.n - 1; i > 0; i--)
        h[a.pai[a.ordem[i]]] += mistura(h[a.ordem[i]]);
    return h;
}
pair<ull, ull> hash_livre(const vector<vi>& adj) {
    vi c = centros(adj);
    ull a = hash_raiz(adj, c[0])[c[0]], b = hash_raiz(adj, c.back())[c.back()];
    return minmax(a, b);
}
vector<ull> hash_todas(const vector<vi>& adj) {     // rerooting
    Arvore a(adj, 0);
    vector<ull> h = hash_raiz(adj, 0), t = h;
    for (int v : a.ordem)
        if (int p = a.pai[v]; p != -1)              // tira v do pai e
            t[v] = h[v] + mistura(t[p] - mistura(h[v]));    // pendura o pai
    return t;
}
vi ids_raiz(const vector<vi>& adj, int r, map<vi, int>& ids) {
    Arvore a(adj, r);
    vi id(a.n);
    vector<vi> f(a.n);                  // ids dos filhos
    for (int i = a.n - 1; i >= 0; i--) {
        int v = a.ordem[i];
        sort(all(f[v]));
        id[v] = ids.emplace(f[v], sz(ids)).first->second;
        if (i) f[a.pai[v]].push_back(id[v]);
    }
    return id;
}
