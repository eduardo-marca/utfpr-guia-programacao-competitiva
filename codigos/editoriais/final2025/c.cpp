#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2025 C (Clean Streets): o valor por hora ótimo é algum L/H.
// Varredura nesse valor; os S serviços vão aos mais rápidos, com uma
// Fenwick indexada por H. O(N log).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, s, k;
    cin >> n >> s >> k;
    struct Evento { ll num, den; int tipo, h; };   // valor por hora = num/den
    vector<Evento> ev;
    for (int i = 0; i < n; i++) {
        int h, l, u;
        cin >> h >> l >> u;
        ev.push_back({l, h, 0, h});                // entra
        ev.push_back({u, h, 2, h});                // sai depois das consultas
    }
    sort(all(ev), [](const Evento& a, const Evento& b) {
        ll x = a.num * b.den, y = b.num * a.den;
        return x != y ? x < y : a.tipo < b.tipo;
    });
    const int LOG = 17, H = 1 << LOG;
    vll cap(H + 1, 0), custo(H + 1, 0);            // ruas; ruas vezes H
    auto soma = [&](int h, ll sinal) {
        ll c = k / h * sinal;
        for (int i = h; i <= H; i += i & -i) cap[i] += c, custo[i] += c * h;
    };
    ll melhor_n = -1, melhor_d = 1, total = 0;
    for (int i = 0; i < sz(ev); i++) {
        auto [num, den, tipo, h] = ev[i];
        soma(h, tipo ? -1 : 1);
        total += k / h * (tipo ? -1 : 1);
        bool ultimo = i + 1 == sz(ev) || ev[i + 1].tipo ||
                      ev[i + 1].num * den != num * ev[i + 1].den;
        if (tipo || !ultimo || total < s) continue;
        ll falta = s, horas = 0;                   // as s ruas mais rápidas
        int p = 0;
        for (int j = LOG; j >= 0; j--) {
            int q = p + (1 << j);
            if (q <= H && cap[q] < falta)
                p = q, falta -= cap[q], horas += custo[q];
        }
        horas += falta * (p + 1);
        if (melhor_n < 0 || horas * num * melhor_d < melhor_n * den) {
            melhor_n = horas * num, melhor_d = den;
            ll g = __gcd(melhor_n, melhor_d);
            melhor_n /= g, melhor_d /= g;
        }
    }
    if (melhor_n < 0) cout << "*\n";
    else cout << melhor_n << ' ' << melhor_d << '\n';
}
