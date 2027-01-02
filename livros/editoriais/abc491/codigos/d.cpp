#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    sort(a.begin(), a.end());
    ll acima = accumulate(a.begin(), a.end(), 0LL);  // soma dos a[i] > piso

    // Depois de cada anúncio, quem começou com a tem soma + max(a, piso).
    ll soma = 0, piso = 0;
    int k = 0;  // a[0..k-1] <= piso: esses participantes valem o piso

    int q;
    cin >> q;
    while (q--) {
        ll x;
        cin >> x;
        soma += x;
        piso = max(piso, -soma);
        while (k < n && a[k] <= piso) acima -= a[k++];
        cout << n * soma + k * piso + acima << '\n';
    }
}
