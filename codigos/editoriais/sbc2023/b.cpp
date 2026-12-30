#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;

// SBC 2023 B (Baralho Embaralhado): menor número de embaralhamentos
// justos. Conta os blocos de valores consecutivos em ordem. O(n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi pos(n + 1);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        pos[x] = i;
    }
    int blocos = 1, k = 0;
    for (int x = 1; x < n; x++) blocos += pos[x + 1] < pos[x];
    while ((1 << k) < blocos) k++;     // cada embaralhamento dobra
    cout << k << '\n';
}
