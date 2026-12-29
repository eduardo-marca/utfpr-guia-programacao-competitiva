#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long w;
    cin >> n >> w;
    vector<pair<long long, long long>> queijos(n);  // (sabor, gramas)
    for (auto& [a, b] : queijos) cin >> a >> b;
    // Do maior sabor por grama para o menor.
    sort(queijos.rbegin(), queijos.rend());

    long long total = 0;
    for (auto [a, b] : queijos) {
        long long usa = min(b, w);  // tudo o que cabe deste queijo
        total += usa * a;
        w -= usa;
    }
    cout << total << '\n';
}
