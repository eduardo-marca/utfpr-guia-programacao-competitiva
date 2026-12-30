#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    int m;
    cin >> n >> m;

    // Fatoração: pares (primo, expoente).
    vector<pair<long long, int>> fatores;
    for (long long p = 2; p * p <= n; p++) {
        int e = 0;
        while (n % p == 0) n /= p, e++;
        if (e > 0) fatores.push_back({p, e});
    }
    if (n > 1) fatores.push_back({n, 1});

    // visto[i][r]: o resto r já apareceu depois de escolher os expoentes
    // dos primos 0..i em alguma rodada (esta ou uma anterior).
    vector<vector<char>> visto(fatores.size(), vector<char>(m));
    vector<int> resp(m, -1), novos{1 % m};

    for (int t = 1; !novos.empty(); t++) {
        // Multiplica os restos novos por todos os divisores de N, um primo
        // por vez. Só segue adiante o que ainda não tinha aparecido.
        for (size_t i = 0; i < fatores.size(); i++) {
            auto [p, e] = fatores[i];
            vector<int> proximos;
            for (long long r : novos)
                for (int j = 0; j <= e; j++) {
                    if (!visto[i][r]) {
                        visto[i][r] = true;
                        proximos.push_back(r);
                    }
                    r = r * (p % m) % m;
                }
            novos = proximos;
        }
        // O que chegou ao fim pela primeira vez tem resposta t.
        vector<int> proximos;
        for (int r : novos)
            if (resp[r] == -1) {
                resp[r] = t;
                proximos.push_back(r);
            }
        novos = proximos;
    }

    for (int r : resp) cout << r << '\n';
}
