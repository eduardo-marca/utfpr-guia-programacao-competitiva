#include <bits/stdc++.h>
using namespace std;
using ld = long double;
using pii = pair<int, int>;
#define all(x) (x).begin(), (x).end()

// Final 2024 J (Jigsaw of Shadows): união dos intervalos
// [x, x + h / tan(teta)]. O(N log N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int teta, n;
    cin >> teta >> n;
    vector<pii> p(n);
    for (auto& [x, h] : p) cin >> x >> h;
    sort(all(p));
    ld t = tan(teta * acosl(-1) / 180), fim = 0, res = 0;
    for (auto [x, h] : p) {
        ld ate = x + h / t;
        res += max<ld>(0, ate - max<ld>(fim, x));
        fim = max(fim, ate);
    }
    cout << fixed << setprecision(6) << res << '\n';
}
