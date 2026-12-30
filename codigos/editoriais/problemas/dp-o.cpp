#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;
    int n;
    cin >> n;
    vector<int> aceita(n, 0);  // bit j ligado: compatível com a mulher j
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;
            aceita[i] |= x << j;
        }

    // jeitos[s]: maneiras de dar as mulheres de s aos |s| primeiros homens
    vector<int> jeitos(1 << n, 0);
    jeitos[0] = 1;
    for (int s = 1; s < (1 << n); s++) {
        int homem = __builtin_popcount(s) - 1;  // o último dos |s|
        for (int j = 0; j < n; j++)
            if ((s & aceita[homem]) >> j & 1)
                jeitos[s] = (jeitos[s] + jeitos[s ^ (1 << j)]) % MOD;
    }
    cout << jeitos[(1 << n) - 1] << '\n';
}
