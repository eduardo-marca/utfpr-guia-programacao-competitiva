#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int v = 1; v <= n; v++) {
        sort(adj[v].begin(), adj[v].end());
        cout << adj[v].size();
        for (int u : adj[v]) cout << ' ' << u;
        cout << '\n';
    }
}
