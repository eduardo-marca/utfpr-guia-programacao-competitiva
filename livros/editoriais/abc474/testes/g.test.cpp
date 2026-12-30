// Problema G: os valores de K possíveis contra a lista de todos os caminhos
// (N <= 6), todos os K para N <= 25 e casos com N^2 perto de 10^6.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

struct Caminhos {
    int n, total = 0;
    vector<vector<bool>> visto;
    set<int> ks;
    Caminhos(int n) : n(n), visto(n, vector<bool>(n)) { anda(0, 0, 1, 0, 0); }

    // impares: passos verticais em colunas ímpares, contando a partir de 1.
    void anda(int r, int c, int feitos, int dir, int impares) {
        if (r < 0 || c < 0 || r >= n || c >= n || visto[r][c]) return;
        if (r == n - 1 && c == n - 1) {
            if (feitos < n * n) return;
            total++;
            ks.insert(dir);
            // As duas contas usadas na prova.
            const int m = (n - 1) / 2;
            assert(impares % 2 == 0);
            assert(dir == 2 * m * m + 4 * m - impares);
            return;
        }
        visto[r][c] = true;
        const int v = c % 2 == 0;
        anda(r, c + 1, feitos + 1, dir + 1, impares);
        anda(r, c - 1, feitos + 1, dir, impares);
        anda(r + 1, c, feitos + 1, dir, impares + v);
        anda(r - 1, c, feitos + 1, dir, impares + v);
        visto[r][c] = false;
    }
};

// Roda os casos juntos e devolve quais são Yes, conferindo cada caminho.
vector<bool> confere(const vector<pair<int, int>>& casos) {
    string e = to_string(casos.size()) + "\n";
    for (auto [n, k] : casos) e += to_string(n) + " " + to_string(k) + "\n";
    istringstream saida(roda(e));
    vector<bool> resp;
    for (auto [n, k] : casos) {
        string r, s;
        assert(saida >> r);
        resp.push_back(r == "Yes");
        if (r == "No") continue;
        assert(r == "Yes" && saida >> s && (int)s.size() == n * n - 1);
        assert(count(s.begin(), s.end(), 'R') == k);
        vector<bool> visto(n * n);
        int l = 0, c = 0;
        visto[0] = true;
        for (char ch : s) {
            l += (ch == 'D') - (ch == 'U');
            c += (ch == 'R') - (ch == 'L');
            assert(0 <= l && l < n && 0 <= c && c < n && !visto[l * n + c]);
            visto[l * n + c] = true;
        }
        assert(l == n - 1 && c == n - 1);
    }
    return resp;
}

int main() {
    const vector<int> quantos = {0, 0, 0, 2, 0, 104, 0};
    for (int n = 2; n <= 6; n++) {
        const Caminhos todos(n);
        assert(todos.total == quantos[n]);
        vector<pair<int, int>> casos;
        for (int k = 0; k < n * n; k++) casos.push_back({n, k});
        const auto resp = confere(casos);
        for (int k = 0; k < n * n; k++) assert(resp[k] == todos.ks.count(k));
    }
    for (int n = 7; n <= 25; n++) {
        vector<pair<int, int>> casos;
        for (int k = 0; k < n * n; k++) casos.push_back({n, k});
        const auto resp = confere(casos);
        for (int k = 0; k < n * n; k++)
            assert(resp[k] == (n % 2 == 1 && k % 2 == 0 && k >= n - 1 &&
                               k <= (n * n - 1) / 2));
    }
    for (int k : {998, 1000, 250000, 499000}) {
        assert(confere({{999, k}})[0]);
        assert(!confere({{999, k + 1}})[0]);
    }
    assert(!confere({{1000, 250000}})[0]);
    assert(confere({{5, 10}, {3, 4}, {2, 1}}) ==
           vector<bool>({true, true, false}));
}
