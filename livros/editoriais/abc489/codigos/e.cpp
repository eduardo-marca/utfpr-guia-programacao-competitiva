#include <bits/stdc++.h>
using namespace std;

// Árvore de Fenwick: soma em um ponto e soma de prefixo, índices 1..n.
struct Fenwick {
    vector<int> t;
    Fenwick(int n) : t(n + 1) {}
    void soma(int i) {
        for (; i < (int)t.size(); i += i & -i) t[i]++;
    }
    int prefixo(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> plano(n);  // (S, L)
    for (auto& [s, l] : plano) cin >> s >> l;
    sort(plano.begin(), plano.end());

    // Cada plano j, no papel de quem começa depois, precisa de um plano i
    // com S_i <= S_j + L_j - M e S_i + L_i >= S_j.
    vector<pair<int, int>> consulta;  // (limite para S_i, S_j)
    for (auto [s, l] : plano)
        if (s + l - m >= 1) consulta.push_back({s + l - m, s});
    sort(consulta.begin(), consulta.end());

    Fenwick fim(2 * m);  // guarda S_i + L_i dos planos já inseridos
    long long resp = 0;
    int inseridos = 0;
    for (auto [limite, s] : consulta) {
        while (inseridos < n && plano[inseridos].first <= limite) {
            fim.soma(plano[inseridos].first + plano[inseridos].second);
            inseridos++;
        }
        resp += inseridos - fim.prefixo(s - 1);  // os que têm fim >= s
    }
    cout << resp << '\n';
}
