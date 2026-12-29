#include <bits/stdc++.h>
using namespace std;

map<vector<int>, int> numero;  // códigos dos filhos -> código do nó

vector<vector<int>> le(int n) {
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    return adj;
}

int codigo(const vector<vector<int>>& adj, int raiz) {
    int n = adj.size() - 1;
    vector<int> pai(n + 1, 0), ordem = {raiz}, cod(n + 1);
    for (int i = 0; i < (int)ordem.size(); i++)  // BFS: pais antes
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) {
                pai[v] = ordem[i];
                ordem.push_back(v);
            }
    for (int i = n - 1; i >= 0; i--) {  // de trás para frente: filhos antes
        int u = ordem[i];
        vector<int> filhos;
        for (int v : adj[u])
            if (v != pai[u]) filhos.push_back(cod[v]);
        sort(filhos.begin(), filhos.end());  // a ordem não importa
        // Lista já vista: mesmo código. Nova: o próximo número livre
        cod[u] = numero.emplace(filhos, numero.size()).first->second;
    }
    return cod[raiz];
}

// Retira as folhas em camadas até sobrarem um ou dois nós
vector<int> centros(const vector<vector<int>>& adj) {
    int n = adj.size() - 1, restam = n;
    vector<int> grau(n + 1), camada;
    for (int v = 1; v <= n; v++) {
        grau[v] = adj[v].size();
        if (grau[v] == 1) camada.push_back(v);
    }
    while (restam > 2) {
        restam -= camada.size();
        vector<int> proxima;
        for (int u : camada)
            for (int v : adj[u])
                if (--grau[v] == 1) proxima.push_back(v);
        camada = proxima;
    }
    return camada;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        auto a = le(n), b = le(n);
        numero.clear();
        int alvo = codigo(a, centros(a)[0]);  // um centro de a basta
        bool ok = false;
        for (int c : centros(b))
            if (codigo(b, c) == alvo) ok = true;
        cout << (ok ? "YES" : "NO") << '\n';
    }
}
