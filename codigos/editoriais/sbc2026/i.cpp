#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2026 I (Porquinho-da-Índia): quem aceitou propaga o horário para
// quem depende dele; depois, varredura de chegadas e saídas. O(N log N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int f, n;
    cin >> f >> n;
    vi k(n), p(n);
    map<int, int> ind;                   // amigo -> convite
    for (int i = 0; i < n; i++) cin >> k[i] >> p[i], ind[k[i]] = i;
    vector<vi> dep(n);                   // dep[x]: quem espera por x
    vll ini(n), fim(n);
    vi fila;
    for (int i = 0; i < n; i++) {
        char c;
        cin >> c;
        if (c == 'A') {
            ll t;
            cin >> ini[i] >> t;
            fim[i] = ini[i] + t;
            fila.push_back(i);
        } else if (c == 'T') {
            int x;
            cin >> x;
            if (ind.count(x)) dep[ind[x]].push_back(i);
        }
    }
    vector<pll> ev;                      // (minuto, variação de pessoas)
    for (int a = 0; a < sz(fila); a++) {
        int i = fila[a];
        ev.push_back({ini[i], p[i]});
        ev.push_back({fim[i], -p[i]});
        for (int j : dep[i])
            ini[j] = ini[i], fim[j] = fim[i], fila.push_back(j);
    }
    sort(all(ev));                       // no empate, as saídas vêm antes
    ll agora = 0, res = 0;
    for (auto [t, d] : ev) agora += d, res = max(res, agora);
    cout << res << '\n';
}
