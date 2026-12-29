#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> entrada, baixo;  // entrada[v] = 0 enquanto v não foi visitado
vector<bool> necessaria;
int relogio = 0;

// Busca em profundidade com pilha própria: num caminho com 10^5 cidades, a
// recursão teria 10^5 chamadas abertas e poderia estourar a pilha do programa.
void dfs(int raiz) {
    vector<int> pai(adj.size(), 0), prox(adj.size(), 0);
    vector<int> pilha = {raiz};
    int filhos_da_raiz = 0;
    entrada[raiz] = baixo[raiz] = ++relogio;
    while (!pilha.empty()) {
        int v = pilha.back();
        if (prox[v] < (int)adj[v].size()) {
            int u = adj[v][prox[v]++];  // próximo vizinho ainda não olhado
            if (u == pai[v]) continue;
            if (entrada[u]) {           // aresta de retorno
                baixo[v] = min(baixo[v], entrada[u]);
            } else {                    // u vira filho de v
                pai[u] = v;
                entrada[u] = baixo[u] = ++relogio;
                pilha.push_back(u);
            }
        } else {  // v terminou: conta ao pai até onde a subárvore alcança
            pilha.pop_back();
            int p = pai[v];
            if (p == 0) continue;
            baixo[p] = min(baixo[p], baixo[v]);
            if (p == raiz) filhos_da_raiz++;
            else if (baixo[v] >= entrada[p]) necessaria[p] = true;
        }
    }
    // A raiz só separa o grafo se tiver dois ou mais filhos.
    if (filhos_da_raiz >= 2) necessaria[raiz] = true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    adj.resize(n + 1);
    entrada.assign(n + 1, 0);
    baixo.assign(n + 1, 0);
    necessaria.assign(n + 1, false);
    while (m--) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1);  // o grafo é conexo: uma busca visita tudo

    cout << count(necessaria.begin(), necessaria.end(), true) << '\n';
    for (int v = 1; v <= n; v++)
        if (necessaria[v]) cout << v << ' ';
    cout << '\n';
}
