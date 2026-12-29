#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> v(n);  // (começo, fim)
    for (auto& [l, r] : v) cin >> l >> r;
    sort(v.begin(), v.end());  // pela ordem do começo

    auto [ini, fim] = v[0];  // bloco que está sendo montado
    for (auto [l, r] : v) {
        if (l <= fim) {
            fim = max(fim, r);  // encosta no bloco ou entra nele
        } else {
            cout << ini << ' ' << fim << '\n';  // há um buraco
            ini = l;
            fim = r;
        }
    }
    cout << ini << ' ' << fim << '\n';
}
