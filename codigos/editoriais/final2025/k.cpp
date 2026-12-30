#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()

// Final 2025 K (Kings Conquest): ou os K movimentos se dividem entre largura
// e altura, ou um só rei anda os K na diagonal. O(N log N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll k;
    cin >> n >> k;
    vll x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    if (n == 1) x.push_back(x[0]), y.push_back(y[0]), n = 2, k = 0;
    ll res = 0;
    vll a = x, b = y;
    sort(all(a)), sort(all(b));
    ll larg = a[n - 1] - a[0] + 1, alt = b[n - 1] - b[0] + 1;
    ll meio = clamp((alt + k - larg) / 2, 0LL, k);
    for (ll p = max(0LL, meio - 1); p <= min(k, meio + 1); p++)
        res = max(res, (larg + p) * (alt + k - p));
    // o rei i vai para um canto; o lado oposto fica com os outros reis
    for (int i = 0; i < n; i++) {
        ll dir = x[i] == a[n - 1] ? a[n - 2] : a[n - 1];
        ll esq = x[i] == a[0] ? a[1] : a[0];
        ll cima = y[i] == b[n - 1] ? b[n - 2] : b[n - 1];
        ll baixo = y[i] == b[0] ? b[1] : b[0];
        for (ll l : {dir - x[i], x[i] - esq})
            for (ll h : {cima - y[i], y[i] - baixo})
                res = max(res, max(0LL, l + k + 1) * max(0LL, h + k + 1));
    }
    cout << res << '\n';
}
