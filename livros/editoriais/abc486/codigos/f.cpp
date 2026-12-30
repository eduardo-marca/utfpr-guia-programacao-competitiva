#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        ll m;
        cin >> n >> m;
        vector<pair<ll, ll>> v(n);  // (valor, quantidade)
        for (auto& [a, b] : v) cin >> a >> b;
        sort(v.begin(), v.end());

        // Cada bloco (ini, qtd) são qtd pares de custos
        // ini, ini + 1, ..., ini + qtd - 1.
        vector<pair<ll, ll>> blocos;
        vector<pair<ll, ll>> pilha;  // sobras: (valor, quantidade)
        for (int i = 0; i < n; i++) {
            auto [a, b] = v[i];
            if (b > 1) pilha.push_back({a, b - 1});
            // Buracos de a + 1 até fim - 1 (sem fim depois do último).
            ll buraco = a + 1;
            ll fim = i + 1 < n ? v[i + 1].first : LLONG_MAX;
            while (buraco < fim && !pilha.empty()) {
                auto& [valor, qtd] = pilha.back();
                ll usa = min(qtd, fim - buraco);
                blocos.push_back({buraco - valor, usa});
                buraco += usa;
                qtd -= usa;
                if (qtd == 0) pilha.pop_back();
            }
        }

        // Quantos pares têm custo <= x, e quanto eles custam juntos.
        auto ate = [&](ll x) {
            ll pares = 0;
            __int128 soma = 0;
            for (auto [ini, qtd] : blocos) {
                ll k = min(qtd, x - ini + 1);
                if (k <= 0) continue;
                pares += k;
                soma += (__int128)k * (2 * ini + k - 1) / 2;
            }
            return make_pair(pares, soma);
        };

        // Maior x tal que todos os pares de custo <= x cabem em m.
        ll lo = 0, hi = 1000000000000000;  // nenhum custo chega a 10^15
        while (hi - lo > 1) {
            ll x = (lo + hi) / 2;
            if (ate(x).second <= m) lo = x;
            else hi = x;
        }
        auto [pares, soma] = ate(lo);
        ll resto = m - (ll)soma;
        // Com o resto, ainda cabem alguns pares de custo lo + 1.
        ll iguais = ate(lo + 1).first - pares;
        cout << n + pares + min(iguais, resto / (lo + 1)) << '\n';
    }
}
