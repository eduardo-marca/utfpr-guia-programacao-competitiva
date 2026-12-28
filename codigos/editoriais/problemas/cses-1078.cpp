#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int MAX = 2000005;  // um caminho tem até 2n - 2 passos
long long fat[MAX], inv_fat[MAX];

long long potencia(long long b, long long e) {
    long long r = 1;
    for (; e > 0; e /= 2) {
        if (e % 2) r = r * b % MOD;
        b = b * b % MOD;
    }
    return r;
}

// Caminhos que descem dy casas e andam dx para a direita, sem olhar armadilhas.
long long caminhos(int dy, int dx) {
    if (dy < 0 || dx < 0) return 0;
    return fat[dy + dx] * inv_fat[dy] % MOD * inv_fat[dx] % MOD;
}

int main() {
    fat[0] = 1;
    for (int i = 1; i < MAX; i++) fat[i] = fat[i - 1] * i % MOD;
    inv_fat[MAX - 1] = potencia(fat[MAX - 1], MOD - 2);
    for (int i = MAX - 1; i > 0; i--) inv_fat[i - 1] = inv_fat[i] * i % MOD;

    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> p(m);
    for (auto& [y, x] : p) cin >> y >> x;
    p.push_back({n, n});  // o destino entra como a última "armadilha"
    sort(p.begin(), p.end());

    // livre[i] = caminhos de (1, 1) até p[i] sem passar por outra armadilha
    vector<long long> livre(m + 1);
    for (int i = 0; i <= m; i++) {
        auto [y, x] = p[i];
        livre[i] = caminhos(y - 1, x - 1);
        for (int j = 0; j < i; j++) {
            auto [a, b] = p[j];  // p[j] é a primeira armadilha do caminho
            livre[i] = (livre[i] - livre[j] * caminhos(y - a, x - b)) % MOD;
        }
        if (livre[i] < 0) livre[i] += MOD;
    }
    cout << livre[m] << '\n';
}
