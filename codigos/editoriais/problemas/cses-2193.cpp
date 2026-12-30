#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];

    __int128 dobro = 0;    // dobro da área, com sinal
    long long borda = 0;   // pontos inteiros na borda
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        dobro += (__int128)x[i] * y[j] - (__int128)x[j] * y[i];
        borda += gcd(x[j] - x[i], y[j] - y[i]);
    }
    if (dobro < 0) dobro = -dobro;

    // Teorema de Pick: 2A = 2I + B - 2
    long long dentro = (dobro - borda + 2) / 2;
    cout << dentro << ' ' << borda << '\n';
}
