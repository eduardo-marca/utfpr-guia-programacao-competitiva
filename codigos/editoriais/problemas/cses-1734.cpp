#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];
    // Troca cada valor pela posição dele na lista ordenada.
    vector<int> valores(x.begin() + 1, x.end());
    sort(valores.begin(), valores.end());
    for (int i = 1; i <= n; i++)
        x[i] = lower_bound(valores.begin(), valores.end(), x[i]) -
               valores.begin();

    // Agrupa as perguntas pelo fim do intervalo.
    vector<vector<pair<int, int>>> perguntas(n + 1);
    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        perguntas[b].push_back({a, i});
    }

    // Fenwick com 1 na última posição de cada valor
    vector<int> bit(n + 1, 0), ultima(n, 0), resposta(q);
    auto soma = [&](int i, int v) {
        for (; i <= n; i += i & -i) bit[i] += v;
    };
    auto prefixo = [&](int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    for (int b = 1; b <= n; b++) {
        if (ultima[x[b]] != 0) soma(ultima[x[b]], -1);
        soma(b, 1);
        ultima[x[b]] = b;
        for (auto [a, i] : perguntas[b])
            resposta[i] = prefixo(b) - prefixo(a - 1);
    }
    for (int r : resposta) cout << r << '\n';
}
