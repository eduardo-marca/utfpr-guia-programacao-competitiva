#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long w;
    cin >> n >> w;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i] >> b[i];

    long long melhor = 0;  // o conjunto vazio sempre serve
    // O bit i de conj diz se o prato i foi escolhido.
    for (int conj = 0; conj < (1 << n); conj++) {
        long long sabor = 0, volume = 0;
        for (int i = 0; i < n; i++) {
            if (conj >> i & 1) {
                sabor += a[i];
                volume += b[i];
            }
        }
        if (volume <= w) melhor = max(melhor, sabor);
    }
    cout << melhor << '\n';
}
