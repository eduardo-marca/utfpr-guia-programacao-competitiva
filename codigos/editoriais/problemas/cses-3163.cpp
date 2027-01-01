#include <bits/stdc++.h>
using namespace std;

struct Consulta {
    int c, d;   // faixa de valores
    int sinal;  // +1 para o prefixo b, -1 para o prefixo a - 1
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> x(n);
    for (int& v : x) cin >> v;
    vector<int> valores = x;
    sort(valores.begin(), valores.end());
    valores.erase(unique(valores.begin(), valores.end()), valores.end());
    // Quantos valores distintos são menores que v.
    auto menores = [&](int v) {
        return int(lower_bound(valores.begin(), valores.end(), v) -
                   valores.begin());
    };

    vector<vector<Consulta>> em(n + 1);  // em[p]: para o prefixo p
    for (int i = 0; i < q; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        int lo = menores(c), hi = menores(d + 1);
        em[b].push_back({lo, hi, +1, i});
        em[a - 1].push_back({lo, hi, -1, i});
    }

    vector<int> bit(valores.size() + 1);
    auto conta = [&](int k) {  // elementos entre os k menores valores
        int s = 0;
        for (; k > 0; k -= k & -k) s += bit[k];
        return s;
    };
    vector<int> resposta(q);
    for (int p = 1; p <= n; p++) {
        int k = menores(x[p - 1]) + 1;
        for (; k < (int)bit.size(); k += k & -k) bit[k]++;
        for (auto& [lo, hi, sinal, id] : em[p]) {
            resposta[id] += sinal * (conta(hi) - conta(lo));
        }
    }
    for (int r : resposta) cout << r << '\n';
}
