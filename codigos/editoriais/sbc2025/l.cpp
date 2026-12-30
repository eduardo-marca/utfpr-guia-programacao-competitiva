#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;

// SBC 2025 L (LLMs): simulação do previsor de palavras.
// O(q k (m k + n)).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q, k;
    cin >> n;
    vector<string> dic(n);
    map<string, pll> vet;                  // palavra fora daqui: (0, 0)
    for (auto& d : dic) {
        ll x, y;
        cin >> d >> x >> y;
        vet[d] = {x, y};
    }
    cin >> m;
    vector<string> texto(m);
    for (auto& t : texto) cin >> t;
    cin >> q >> k;
    while (q--) {
        int f;
        cin >> f;
        vector<string> frase(f);
        for (auto& p : frase) cin >> p, cout << p << ' ';
        string resp = "*";
        for (int c = k; c > 0 && resp == "*"; c--) {
            ll sx = 0, sy = 0, achou = 0, melhor = LLONG_MIN;
            for (int i = 0; i + c < m; i++)
                if (equal(frase.end() - c, frase.end(), texto.begin() + i)) {
                    pll v = vet[texto[i + c]];
                    sx += v.first, sy += v.second, achou++;
                }
            if (!achou) continue;
            for (auto& d : dic) {          // d . (soma dos candidatos)
                ll p = vet[d].first * sx + vet[d].second * sy;
                if (p > melhor) melhor = p, resp = d;
            }
        }
        cout << resp << '\n';
    }
}
