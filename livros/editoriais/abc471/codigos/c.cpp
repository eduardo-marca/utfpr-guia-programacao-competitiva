#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    sort(a.begin(), a.end());

    // Os cookies que sobram são a[0..esq] e a[dir..n-1]. Tudo entre os dois
    // já foi recolhido.
    int dir = lower_bound(a.begin(), a.end(), 0) - a.begin();
    int esq = dir - 1;
    long long pos = 0, total = 0;
    while (esq >= 0 || dir < n) {
        // No empate, vale a menor coordenada: a da esquerda.
        bool vai_esq = dir == n ||
                       (esq >= 0 && pos - a[esq] <= a[dir] - pos);
        long long destino = vai_esq ? a[esq--] : a[dir++];
        total += abs(destino - pos);
        pos = destino;
    }
    cout << total << '\n';
}
