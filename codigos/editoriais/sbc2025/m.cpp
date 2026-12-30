#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;

// SBC 2025 M (Minas Gerais' walls): maior altura mínima com um reforço
// em escada. Busca binária na altura. O(n log V).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vll x(n);
    for (ll& a : x) cin >> a;
    // o reforço em j soma k - (j - i) ao trecho i, se i <= j < i + k
    auto cabe = [&](ll h) {
        ll lo = 0, hi = n - 1;             // j que servem para todos
        for (int i = 0; i < n; i++)
            if (x[i] < h) {
                lo = max(lo, (ll)i);
                hi = min(hi, i + k - (h - x[i]));
            }
        return lo <= hi;
    };
    ll lo = 1, hi = 3e9;                   // cabe(lo) e não cabe(hi)
    while (hi - lo > 1) {
        ll h = (lo + hi) / 2;
        (cabe(h) ? lo : hi) = h;
    }
    cout << lo << '\n';
}
