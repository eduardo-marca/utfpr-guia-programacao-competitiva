// Problema G:
// 1. N <= 5: calcula o menor valor esperado entre todas as estratégias e
//    confere que é o da estratégia do texto, 2N - (1 + 1/2 + ... + 1/N);
// 2. N <= 8: joga essa estratégia em todas as N! ordens;
// 3. N <= 60 e alguns maiores: compara com a recorrência de Stirling.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

// visto[p]: valor da carta p, ou 0 se ela ainda não foi virada. As cartas
// comidas são as que têm valor menor que x.
double melhor_esperanca(vector<int> visto, int x,
                        map<pair<vector<int>, int>, double>& memo) {
    int n = visto.size();
    if (x > n) return 0;
    auto chave = make_pair(visto, x);
    if (memo.count(chave)) return memo[chave];
    double melhor = 1e18;
    vector<int> novos;  // valores ainda não vistos
    for (int v = 1; v <= n; v++)
        if (!count(visto.begin(), visto.end(), v)) novos.push_back(v);
    for (int p = 0; p < n; p++) {
        double custo = 1;
        if (visto[p] == x) {
            custo += melhor_esperanca(visto, x + 1, memo);
        } else if (visto[p] == 0) {
            for (int v : novos) {
                vector<int> depois = visto;
                depois[p] = v;
                custo += melhor_esperanca(depois, x + (v == x), memo) /
                         novos.size();
            }
        } else {
            continue;  // virar de novo uma carta errada não muda nada
        }
        melhor = min(melhor, custo);
    }
    return memo[chave] = melhor;
}

string consulta(int n, long long k) {
    return roda(to_string(n) + " " + to_string(k));
}

int main() {
    for (int n = 1; n <= 5; n++) {
        map<pair<vector<int>, int>, double> memo;
        double esperado = 2 * n;
        for (int i = 1; i <= n; i++) esperado -= 1.0 / i;
        assert(abs(melhor_esperanca(vector<int>(n, 0), 1, memo) - esperado) <
               1e-9);
    }
    for (int n = 1; n <= 8; n++) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        map<int, ll> freq;
        ll total = 0;
        do {
            vector<bool> visto(n + 1, false);
            int x = 1, nova = 0, ops = 0;
            while (x <= n) {
                ops++;
                if (visto[x]) {
                    x++;
                } else {
                    int v = p[nova++];
                    visto[v] = true;
                    if (v == x) x++;
                }
            }
            freq[ops]++, total++;
        } while (next_permutation(p.begin(), p.end()));
        for (int k = n; k <= 2 * n + 2; k++) {
            ll prob = freq[k] * potencia(total, MOD - 2) % MOD;
            assert(consulta(n, k) == to_string(prob) + "\n");
        }
        assert(consulta(n, 1000000000) == "0\n");
    }
    // s[m]: coeficiente de z^m em z (z + 1) ... (z + n - 1)
    vector<ll> s = {1};
    ll fat = 1;
    for (int n = 1; n <= 1025; n++) {
        s.push_back(0);
        for (int m = n; m >= 0; m--)
            s[m] = (s[m] * (n - 1) + (m > 0 ? s[m - 1] : 0)) % MOD;
        fat = fat * n % MOD;
        if (n > 60 && n != 511 && n != 512 && n != 1000 && n != 1025) continue;
        for (int m = 1; m <= n; m += n <= 60 ? 1 : 37)
            assert(consulta(n, 2 * n - m) ==
                   to_string(s[m] * potencia(fat, MOD - 2) % MOD) + "\n");
    }
}
