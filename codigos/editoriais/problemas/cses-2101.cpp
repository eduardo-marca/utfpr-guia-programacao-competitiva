#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    // dia[v]: quando v deixou de ser representante (infinito se ainda é)
    const int INFINITO = INT_MAX;
    vector<int> pai(n + 1), tam(n + 1, 1), dia(n + 1, INFINITO);
    iota(pai.begin(), pai.end(), 0);
    for (int d = 1; d <= m; d++) {
        int a, b;
        cin >> a >> b;
        // Sem compressão de caminhos: os dias das ligações são necessários.
        while (pai[a] != a) a = pai[a];
        while (pai[b] != b) b = pai[b];
        if (a == b) continue;
        if (tam[a] > tam[b]) swap(a, b);
        pai[a] = b;  // o menor entra no maior
        tam[b] += tam[a];
        dia[a] = d;
    }

    while (q--) {
        int a, b, resposta = 0;
        cin >> a >> b;
        while (a != b) {
            // Sobe pela ligação mais antiga das duas.
            if (dia[a] > dia[b]) swap(a, b);
            if (dia[a] == INFINITO) {
                resposta = -1;
                break;
            }
            resposta = dia[a];
            a = pai[a];
        }
        cout << resposta << '\n';
    }
}
