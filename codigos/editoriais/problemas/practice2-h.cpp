#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> viz, inv;
vector<int> ordem, comp;

void visita(int v) {
    comp[v] = 0;
    for (int u : viz[v])
        if (comp[u] == -1) visita(u);
    ordem.push_back(v);
}

void marca(int v, int c) {
    comp[v] = c;
    for (int u : inv[v])
        if (comp[u] == 0) marca(u, c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long d;
    cin >> n >> d;
    // Opção 2i: bandeira i em X. Opção 2i + 1: bandeira i em Y.
    vector<long long> lugar(2 * n);
    for (auto& x : lugar) cin >> x;

    viz.resize(2 * n);
    inv.resize(2 * n);
    for (int a = 0; a < 2 * n; a++)
        for (int b = 0; b < 2 * n; b++) {
            if (a / 2 == b / 2 || abs(lugar[a] - lugar[b]) >= d) continue;
            // a e b brigam: quem escolhe a precisa da outra opção de b.
            viz[a].push_back(b ^ 1);
            inv[b ^ 1].push_back(a);
        }

    // Componentes fortemente conexas (Kosaraju), em ordem topológica.
    comp.assign(2 * n, -1);
    for (int v = 0; v < 2 * n; v++)
        if (comp[v] == -1) visita(v);
    int c = 0;
    for (int i = 2 * n - 1; i >= 0; i--)
        if (comp[ordem[i]] == 0) marca(ordem[i], ++c);

    for (int i = 0; i < n; i++)
        if (comp[2 * i] == comp[2 * i + 1]) {
            cout << "No\n";
            return 0;
        }
    cout << "Yes\n";
    for (int i = 0; i < n; i++) {
        // Vale a opção que aparece depois na ordem topológica.
        bool usaX = comp[2 * i] > comp[2 * i + 1];
        cout << lugar[usaX ? 2 * i : 2 * i + 1] << '\n';
    }
}
