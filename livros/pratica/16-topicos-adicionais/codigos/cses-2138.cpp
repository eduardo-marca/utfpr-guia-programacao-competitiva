// CSES 2138 (Reachable Nodes): num DAG, quantos vértices cada vértice
// alcança (contando ele mesmo). Destinos em blocos de 64, máscara de 64
// bits por vértice, na ordem topológica inversa. O(n (n + m) / 64).
// Cole aqui o bitset da apostila (bitset.cpp):
#include "capitulos/16-topicos-adicionais/codigos/bitset.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vi> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a - 1].push_back(b - 1);
    }
    vi r = alcancaveis(n, adj);
    for (int v = 0; v < n; v++) cout << r[v] << " \n"[v == n - 1];
}
