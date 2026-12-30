// Otimizações com bitset (operações em blocos de 64 bits).

// Somas de subconjuntos: bit s ligado <=> alguma subcoleção de a soma s.
// O(n * S / 64). S = maior soma considerada (constante de compilação).
const int S = 100001;
bitset<S> somas_subconjuntos(const vi& a) {
    bitset<S> b;
    b[0] = 1;
    for (int x : a) b |= b << x;                // usa ou não usa x
    return b;
}

// Alcançabilidade em DAG: alc[v] = quantos vértices v alcança (contando
// ele mesmo). Processa os destinos em blocos de 64, com uma máscara de
// 64 bits por vértice: O(n (n + m) / 64) de tempo e O(n + m) de memória.
vi alcancaveis(int n, const vector<vi>& adj) {
    vi grau(n, 0), ordem, alc(n, 0);
    for (int v = 0; v < n; v++) for (int u : adj[v]) grau[u]++;
    for (int v = 0; v < n; v++) if (!grau[v]) ordem.push_back(v);
    for (int i = 0; i < sz(ordem); i++)             // ordem topológica
        for (int u : adj[ordem[i]]) if (!--grau[u]) ordem.push_back(u);
    vector<ull> m(n);
    for (int b = 0; b < n; b += 64) {               // destinos b..b+63
        for (int i = n - 1; i >= 0; i--) {          // de trás para frente
            int v = ordem[i];
            m[v] = (v >= b && v < b + 64) ? 1ULL << (v - b) : 0;
            for (int u : adj[v]) m[v] |= m[u];
        }
        for (int v = 0; v < n; v++) alc[v] += __builtin_popcountll(m[v]);
    }
    return alc;
}
