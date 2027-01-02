#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        ll a, b, c, d, l, r;
        cin >> a >> b >> c >> d >> l >> r;
        const ll det = abs(a * d - b * c);
        auto x = [&](ll k) { return (a * k + b) / (c * k + d); };
        // O passo de k para k + 1 (sem o piso) tem tamanho menor que 1?
        auto passo_curto = [&](ll k) {
            return (__int128)(c * k + d) * (c * k + c + d) > det;
        };

        // p: primeiro k de [l, r) com passo curto, ou r se não houver
        ll lo = l, hi = r;
        while (lo < hi) {
            ll m = (lo + hi) / 2;
            if (passo_curto(m)) hi = m;
            else lo = m + 1;
        }
        const ll p = lo;
        // X_l, ..., X_p são todos diferentes; de X_p a X_r, nenhum inteiro
        // é pulado.
        cout << (p - l) + abs(x(p) - x(r)) + 1 << '\n';
    }
}
