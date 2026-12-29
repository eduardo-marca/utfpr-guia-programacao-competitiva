#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Devolve g = mdc(a, b) e preenche x, y com a*x + b*y = g (a, b >= 0).
ll euclides(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll g = euclides(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

int main() {
    ll a, b, c;
    cin >> a >> b >> c;
    ll x, y;
    ll g = euclides(abs(a), abs(b), x, y);
    if (c % g != 0) {
        cout << -1 << '\n';
        return 0;
    }
    if (a < 0) x = -x;  // |a| * x = a * (-x)
    if (b < 0) y = -y;
    ll fator = -c / g;  // queremos a*x + b*y = -c
    cout << x * fator << ' ' << y * fator << '\n';
}
