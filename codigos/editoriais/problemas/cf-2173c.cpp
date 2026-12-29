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
        ll k;
        cin >> n >> k;
        vector<ll> a(n);
        for (ll& x : a) cin >> x;
        sort(a.begin(), a.end());
        a.erase(unique(a.begin(), a.end()), a.end());

        vector<bool> coberto(a.size(), false);
        vector<ll> b;
        bool possivel = true;
        for (size_t i = 0; i < a.size() && possivel; i++) {
            if (coberto[i]) continue;
            b.push_back(a[i]);  // escolha obrigatória
            for (ll mult = a[i]; mult <= k; mult += a[i]) {
                auto it = lower_bound(a.begin(), a.end(), mult);
                if (it == a.end() || *it != mult) {
                    possivel = false;  // falta um múltiplo: pare já
                    break;
                }
                coberto[it - a.begin()] = true;
            }
        }
        if (!possivel) {
            cout << -1 << '\n';
            continue;
        }
        cout << b.size() << '\n';
        for (ll x : b) cout << x << ' ';
        cout << '\n';
    }
}
