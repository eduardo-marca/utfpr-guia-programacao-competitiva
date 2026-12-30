#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;

// SBC 2025 I (Investigating Quadradômeda): maior r1 com r(i+1) = d(i) -
// r(i) e 1 <= r(i) < d(i). Todo raio é r1 ou -r1 mais uma constante. O(n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vll x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    ll lo = 1, hi = 4e18, c = 0, s = 1;    // r(i) = s * r1 + c
    for (int i = 0; i + 1 < n; i++) {
        ll d = abs(x[i] - x[i + 1]) + abs(y[i] - y[i + 1]);
        ll a = 1 - c, b = d - 1 - c;       // a <= s * r1 <= b
        if (s < 0) tie(a, b) = pll(-b, -a);
        lo = max(lo, a), hi = min(hi, b);
        s = -s, c = d - c;
    }
    cout << (lo <= hi ? hi : -1) << '\n';
}
