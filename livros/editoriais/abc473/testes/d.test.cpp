// Problema D: casos pequenos contra um contador que passa por todas as
// sequências com elementos de 0 a K; casos no limite, com a quantidade de
// linhas conferida por uma DP.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

// Quantas sequências de tamanho n têm soma i * A_i igual a cada valor.
vector<long long> quantidades(int n, int k) {
    vector<long long> dp(k + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int s = i; s <= k; s++)
            dp[s] = min(dp[s] + dp[s - i], (long long)1e15);
    return dp;
}

int main() {
    for (int n = 1; n <= 5; n++)
        for (int k = 1; k <= (n <= 3 ? 25 : 9); k++) {
            vector<int> a(n, 0);
            string esperado;
            while (true) {
                int soma = 0;
                for (int i = 0; i < n; i++) soma += (i + 1) * a[i];
                if (soma == k)
                    for (int i = 0; i < n; i++)
                        esperado += to_string(a[i]) + (i + 1 < n ? " " : "\n");
                int i = n - 1;  // próxima sequência em ordem lexicográfica
                while (i >= 0 && a[i] == k) a[i--] = 0;
                if (i < 0) break;
                a[i]++;
            }
            assert(roda(to_string(n) + " " + to_string(k)) == esperado);
        }
    // Para cada N, o maior K permitido.
    for (int n = 1; n <= 10; n++) {
        vector<long long> dp = quantidades(n, 200000);
        int k = 200000;
        while (dp[k] > 300000) k--;
        string saida = roda(to_string(n) + " " + to_string(k));
        assert(count(saida.begin(), saida.end(), '\n') == dp[k]);
        long long folhas = 0;  // chamadas com i == n
        for (int r = 0; r < n && r <= k; r++) folhas += dp[k - r];
        assert(folhas <= n * dp[k]);
    }
}
