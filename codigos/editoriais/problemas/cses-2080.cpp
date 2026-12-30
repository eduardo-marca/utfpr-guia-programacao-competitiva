#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<bool> removido;
vector<int> pai, tam, prof, ordem;

// Lista em ordem os vértices alcançáveis de r sem passar por removidos.
void percorre(int r, int p) {
    ordem = {r};
    pai[r] = p;
    for (int i = 0; i < (int)ordem.size(); i++) {
        int u = ordem[i];
        for (int v : adj[u])
            if (v != pai[u] && !removido[v]) {
                pai[v] = u;
                ordem.push_back(v);
            }
    }
}

// Centroide do pedaço de árvore que contém r.
int centroide(int r) {
    percorre(r, 0);
    int total = ordem.size();
    for (int i = total - 1; i >= 0; i--) {
        int u = ordem[i];
        tam[u] = 1;
        for (int v : adj[u])
            if (v != pai[u] && !removido[v]) tam[u] += tam[v];
        // O primeiro, de baixo para cima, com pelo menos metade dos vértices.
        if (2 * tam[u] >= total) return u;
    }
    return r;
}

// quantos[d]: vértices a distância d de c, pelo lado do vizinho v.
vector<int> distancias(int c, int v) {
    percorre(v, c);
    vector<int> quantos(1, 0);
    prof[c] = 0;
    for (int u : ordem) {
        prof[u] = prof[pai[u]] + 1;
        if (prof[u] == (int)quantos.size()) quantos.push_back(0);
        quantos[prof[u]]++;
    }
    return quantos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> n >> k;
    adj.resize(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    removido.assign(n + 1, false);
    pai.assign(n + 1, 0);
    tam = prof = pai;

    long long resposta = 0;
    vector<int> pedacos = {1};  // um vértice de cada pedaço por resolver
    while (!pedacos.empty()) {
        int c = centroide(pedacos.back());
        pedacos.pop_back();
        // total[d]: vértices a distância d de c nos lados já vistos
        vector<int> total = {1};
        for (int v : adj[c]) {
            if (removido[v]) continue;
            vector<int> lado = distancias(c, v);
            for (int d = 1; d < (int)lado.size() && d <= k; d++)
                if (k - d < (int)total.size())
                    resposta += (long long)lado[d] * total[k - d];
            if (total.size() < lado.size()) total.resize(lado.size(), 0);
            for (int d = 1; d < (int)lado.size(); d++) total[d] += lado[d];
            pedacos.push_back(v);
        }
        removido[c] = true;
    }
    cout << resposta << '\n';
}
