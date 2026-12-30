// Aho-Corasick: busca simultânea de vários padrões (minúsculas).
// Constrói a trie, os links de sufixo (BFS) e o autômato completo
// go[v][c]. O(L * 26) para construir, L = soma dos tamanhos.
struct Aho {
    vector<array<int, 26>> go;
    vi link, ordem;                             // ordem: BFS dos nós
    vector<vi> fim_de;                          // padrões que terminam no nó
    Aho() {
        go.push_back({}), go[0].fill(-1);
        link.push_back(0), fim_de.push_back({});
    }
    void insere(const string& s, int id) {
        int v = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (go[v][c] == -1) {
                go[v][c] = sz(go);
                go.push_back({}), go.back().fill(-1);
                link.push_back(0), fim_de.push_back({});
            }
            v = go[v][c];
        }
        fim_de[v].push_back(id);
    }
    void constroi() {
        ordem = {0};
        for (int i = 0; i < sz(ordem); i++) {
            int v = ordem[i];
            for (int c = 0; c < 26; c++) {
                int u = go[v][c];
                if (u == -1) {                  // transição que falha:
                    go[v][c] = v ? go[link[v]][c] : 0;  // copia a do link
                } else {
                    link[u] = v ? go[link[v]][c] : 0;
                    ordem.push_back(u);
                }
            }
        }
    }
    // ocorrências de cada padrão (np padrões) no texto. Cada posição do
    // texto marca o estado atual; a contagem sobe pela árvore de links
    // (ordem BFS invertida). O(|texto| + L).
    vll conta(const string& texto, int np) {
        vll vis(sz(go), 0), res(np, 0);
        int v = 0;
        for (char ch : texto) v = go[v][ch - 'a'], vis[v]++;
        for (int i = sz(ordem) - 1; i > 0; i--)
            vis[link[ordem[i]]] += vis[ordem[i]];
        for (int u = 0; u < sz(go); u++)
            for (int id : fim_de[u]) res[id] += vis[u];
        return res;
    }
};
