#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;
    int n;
    cin >> n;
    int total = n * (n + 1) / 2;
    if (total % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }
    int metade = total / 2;

    // maneiras[s]: quantos conjuntos de números de 1 a n - 1 somam s.
    // O número n fica sempre no outro grupo, para não contar em dobro.
    vector<int> maneiras(metade + 1, 0);
    maneiras[0] = 1;
    for (int v = 1; v < n; v++)
        for (int s = metade; s >= v; s--)
            maneiras[s] = (maneiras[s] + maneiras[s - v]) % MOD;
    cout << maneiras[metade] << '\n';
}
