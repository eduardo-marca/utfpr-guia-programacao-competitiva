// Problema A: contra todos os subconjuntos, para -7 <= l <= r <= 7, e
// contra uma DP sobre a soma, para todos os pares da entrada possível.
#include "scripts/teste_solucao.hpp"
#include "../codigos/a.cpp"
#undef main

int subconjuntos(int l, int r) {
    int n = r - l + 1, melhor = 0;
    for (int m = 1; m < 1 << n; m++) {
        int soma = 0;
        for (int i = 0; i < n; i++)
            if (m >> i & 1) soma += l + i;
        if (soma >= l && soma <= r && (m >> (soma - l) & 1))
            melhor = max(melhor, __builtin_popcount(m));
    }
    return n - melhor;
}

int main() {
    string e, certo;
    int casos = 0;
    for (int l = -7; l <= 7; l++)
        for (int r = l; r <= 7; r++, casos++) {
            e += to_string(l) + " " + to_string(r) + "\n";
            certo += to_string(subconjuntos(l, r)) + "\n";
        }
    assert(roda(to_string(casos) + "\n" + e) == certo);

    // Os números que ficam com o bonito somam zero. Para cada l, a DP guarda,
    // por soma, o maior conjunto de números de l a r, com r crescente. Se o
    // melhor de soma zero não é a lousa toda, sobra alguém para ser o bonito.
    const int D = 5050;
    e.clear(), certo.clear(), casos = 0;
    for (int l = -100; l <= 100; l++) {
        vector<int> dp(2 * D + 1, INT_MIN / 2);
        dp[D] = 0;
        for (int r = l; r <= 100; r++, casos++) {
            vector<int> novo = dp;
            for (int s = 0; s <= 2 * D; s++)
                if (s + r >= 0 && s + r <= 2 * D)
                    novo[s + r] = max(novo[s + r], dp[s] + 1);
            dp = novo;
            int n = r - l + 1;
            int ficam = min(n, dp[D] + 1);
            e += to_string(l) + " " + to_string(r) + "\n";
            certo += to_string(n - ficam) + "\n";
        }
    }
    assert(roda(to_string(casos) + "\n" + e) == certo);
}
