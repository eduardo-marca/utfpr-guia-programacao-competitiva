#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2024 H (Heraclosures): blocos de raiz sobre os eventos. A matriz
// cam[i][j] conta os caminhos de i a j; no começo de cada bloco os totais
// são refeitos, e dentro dele cada consulta soma as mudanças do bloco.
// O(N M + E sqrt(N + M)), com N^2 / 2 inteiros de memória.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll MOD = 1e9 + 7;
    int n, m, e;
    cin >> n;
    vll b(n);
    for (ll& x : b) cin >> x;
    cin >> m;
    vector<vi> chama(n);
    vi grau(n, 0), ordem, pos(n);
    while (m--) {
        int f, g;
        cin >> f >> g;
        chama[f - 1].push_back(g - 1), grau[g - 1]++;
    }
    for (int i = 0; i < n; i++) if (!grau[i]) ordem.push_back(i);
    for (int i = 0; i < sz(ordem); i++)
        for (int g : chama[ordem[i]])
            if (!--grau[g]) ordem.push_back(g);
    reverse(all(ordem));                           // chamadas vêm antes
    for (int i = 0; i < n; i++) pos[ordem[i]] = i;
    vector<vi> cam(n);                             // em posições da ordem
    for (int i = 0; i < n; i++) {
        cam[i].assign(i + 1, 0);
        cam[i][i] = 1;
        for (int g : chama[ordem[i]]) {
            int j = pos[g];
            for (int k = 0; k <= j; k++) {
                cam[i][k] += cam[j][k];
                if (cam[i][k] >= MOD) cam[i][k] -= MOD;
            }
        }
    }
    vll base(n), total(n);
    for (int i = 0; i < n; i++) base[pos[i]] = b[i];
    auto refaz = [&]() {
        for (int i = 0; i < n; i++) {
            total[i] = base[i];
            for (int g : chama[ordem[i]]) total[i] += total[pos[g]];
            total[i] %= MOD;
        }
    };
    refaz();
    const int B = 128;                             // mudanças por bloco
    vector<pll> mud;                               // (posição, diferença)
    cin >> e;
    ll res = 0, k = 0;
    while (e--) {
        char c;
        int i;
        cin >> c >> i;
        i = pos[i - 1];
        if (c == 'U') {
            ll v;
            cin >> v;
            mud.push_back({i, (v - base[i] + MOD) % MOD});
            base[i] = v;
            if (sz(mud) == B) refaz(), mud.clear();
        } else {
            ll t = total[i];
            for (auto [j, d] : mud)
                if (j <= i) t = (t + d * cam[i][j]) % MOD;
            res = (res + ++k % MOD * t) % MOD;
        }
    }
    cout << res << '\n';
}
