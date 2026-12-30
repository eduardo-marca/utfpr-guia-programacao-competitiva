// Problema E: casos pequenos contra todas as divisões; casos médios contra
// uma DP quadrática.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 23000; caso++) {
        bool pequeno = caso < 20000;
        int n = 1 + rng() % (pequeno ? 10 : 200);
        int k = 1 + rng() % (pequeno ? 7 : caso % 2 ? 50 : 1000000000);
        // Com k grande, poucos valores distintos para haver trechos bons.
        int passo = max(1, k / 8);
        vector<long long> p(n + 1, 0);
        string ent = to_string(n) + " " + to_string(k) + "\n";
        for (int i = 0; i < n; i++) {
            long long x = k > 50 ? (rng() % 8) * (long long)passo % k : rng() % k;
            ent += to_string(x) + " ";
            p[i + 1] = p[i] + x;
        }
        int melhor = 0;
        if (pequeno) {
            for (int cortes = 0; cortes < 1 << (n - 1); cortes++) {
                int ini = 0, pontos = 0;
                for (int i = 1; i <= n; i++)
                    if (i == n || (cortes >> (i - 1) & 1)) {
                        pontos += (p[i] - p[ini]) % k == 0;
                        ini = i;
                    }
                melhor = max(melhor, pontos);
            }
        } else {
            vector<int> dp(n + 1, 0);
            for (int i = 1; i <= n; i++)
                for (int j = 0; j < i; j++)
                    dp[i] = max(dp[i], dp[j] + ((p[i] - p[j]) % k == 0));
            melhor = dp[n];
        }
        assert(roda(ent) == to_string(melhor) + "\n");
    }
}
