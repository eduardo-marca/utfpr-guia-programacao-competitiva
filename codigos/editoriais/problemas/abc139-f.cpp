#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> v(n);
    for (auto& [x, y] : v) cin >> x >> y;
    sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
        return atan2(a.second, a.first) < atan2(b.second, b.first);
    });
    long long melhor = 0;  // maior distância ao quadrado
    for (int i = 0; i < n; i++) {
        long long x = 0, y = 0;
        for (int k = 0; k < n; k++) {  // trecho circular que começa em i
            x += v[(i + k) % n].first;
            y += v[(i + k) % n].second;
            melhor = max(melhor, x * x + y * y);
        }
    }
    cout << fixed << setprecision(15) << sqrtl(melhor) << '\n';
}
