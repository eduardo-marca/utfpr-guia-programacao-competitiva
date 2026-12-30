// Menor conjunto de arestas que torna o grafo dirigido fortemente
// conexo (Eswaran e Tarjan). São max(fontes, sumidouros) arestas, com
// fontes e sumidouros do grafo de condensação; 0 se já há uma só SCC.
// O(n + m). Requer scc.cpp.
#include "scc.cpp"

vector<pii> torna_fortemente_conexo(const vector<vi>& adj) {
    SCC s(adj);
    if (s.ncomp == 1) return {};
    int k = s.ncomp;
    vector<vi> dag = s.condensacao();
    vi rep(k), grau_ent(k, 0);               // rep[c] = um vértice de c
    for (int v = 0; v < sz(adj); v++) rep[s.comp[v]] = v;
    for (auto& l : dag) for (int c : l) grau_ent[c]++;
    // acha(c): um sumidouro ainda não visitado, alcançável de c, ou -1
    vector<bool> vis(k, false);
    function<int(int)> acha = [&](int c) {
        vis[c] = true;
        if (dag[c].empty()) return c;
        for (int d : dag[c])
            if (!vis[d]) {
                int r = acha(d);
                if (r != -1) return r;
            }
        return -1;
    };
    // fontes[i] alcança sumid[i] para i < p; depois vêm os que sobraram
    vi fontes, sumid, sobra;
    vector<bool> usado(k, false);
    for (int c = 0; c < k; c++) {
        if (grau_ent[c]) continue;
        int t = acha(c);
        if (t == -1) sobra.push_back(c);
        else fontes.push_back(c), sumid.push_back(t), usado[t] = true;
    }
    int p = sz(fontes);
    fontes.insert(fontes.end(), all(sobra));
    for (int c = 0; c < k; c++)
        if (dag[c].empty() && !usado[c]) sumid.push_back(c);
    vector<pii> novas;
    auto liga = [&](int c, int d) { novas.push_back({rep[c], rep[d]}); };
    for (int i = 0; i < p; i++) liga(sumid[i], fontes[(i + 1) % p]);
    for (int i = p; i < max(sz(fontes), sz(sumid)); i++)
        liga(sumid[i < sz(sumid) ? i : 0], fontes[i < sz(fontes) ? i : 0]);
    return novas;
}
