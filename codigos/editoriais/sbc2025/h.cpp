#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vll = vector<ll>;

// SBC 2025 H (How many teams?): trios cuja união de habilidades é
// exatamente s. Soma sobre subconjuntos, C(f, 3) e a volta.
// O(k 2^k + entrada).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k, m;
    cin >> n >> k;
    auto le = [&]() {
        string s;
        cin >> s;
        return stoi(s, nullptr, 2);
    };
    vll f(1 << k, 0);
    for (int i = 0; i < n; i++) f[le()]++;
    for (int i = 0; i < k; i++)            // f[s]: alunos dentro de s
        for (int s = 0; s < 1 << k; s++)
            if (s >> i & 1) f[s] += f[s ^ (1 << i)];
    for (ll& x : f) x = x * (x - 1) * (x - 2) / 6;
    for (int i = 0; i < k; i++)            // tira os trios menores que s
        for (int s = 0; s < 1 << k; s++)
            if (s >> i & 1) f[s] -= f[s ^ (1 << i)];
    cin >> m;
    while (m--) cout << f[le()] << '\n';
}
