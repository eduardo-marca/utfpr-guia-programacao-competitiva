// Contra o jogo inteiro: todos os quadros com N <= 3 e valores pequenos.
#include "scripts/teste_solucao.hpp"
#include "final2023-b.cpp"
#undef main

// Carlinhos vence? cont: quantos restam de cada valor; dif: vermelho - azul.
map<pair<vi, int>, bool> memo;
const vi VALOR = {0, 1, 2, 4};

bool vence_c(vi c, int dif) {
    if (count(all(c), 0) == sz(c)) return dif != 0;
    auto it = memo.find({c, dif});
    if (it != memo.end()) return it->second;
    bool r = false;
    for (int a = 0; a < 4 && !r; a++) {
        if (!c[a]) continue;
        vi d = c;
        d[a]--;
        bool todas = true;               // todas as respostas perdem?
        for (int b = 0; b < 4 && todas; b++)
            for (int x = 0; x < 4 && todas; x++) {
                vi f = d;
                if (--f[b] < 0 || --f[x] < 0) continue;
                todas = vence_c(f, dif + VALOR[a] - VALOR[b]);
            }
        r = todas;
    }
    return memo[{c, dif}] = r;
}

int main() {
    for (int n = 1; n <= 4; n++)
        for (int a = 0; a <= 3 * n; a++)
            for (int b = 0; a + b <= 3 * n; b++)
                for (int c = 0; a + b + c <= 3 * n; c++) {
                    vi q = {a, b, c, 3 * n - a - b - c};
                    string e = to_string(n) + "\n";
                    for (int i = 0; i < 4; i++)
                        for (int j = 0; j < q[i]; j++)
                            e += to_string(VALOR[i]) + " ";
                    assert(roda(e) == (vence_c(q, 0) ? "Y\n" : "N\n"));
                }
}
