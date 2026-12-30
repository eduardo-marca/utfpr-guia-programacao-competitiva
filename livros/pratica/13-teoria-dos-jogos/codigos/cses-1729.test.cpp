// Compara com a busca recursiva direta (minimax com memória).
#include "scripts/teste_solucao.hpp"
#include "cses-1729.cpp"
#undef main

int main() {
    assert(roda("10 3\n1 3 4\n") == "WLWWWWLWLW\n");
    {   // texto: com {1, 3, 4}, as posições L são 0, 2, 7, 9, 14, 16, ...
        vector<bool> v = posicoes(70, {1, 3, 4});
        for (int x = 0; x <= 70; x++) assert(!v[x] == (x % 7 == 0 || x % 7 == 2));
    }
    mt19937 rng(1729);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 30 + 1;
        set<int> ps = {1};
        int k = rng() % 4;
        while (k--) ps.insert(rng() % n + 1);
        vi p(all(ps));
        string in = to_string(n) + " " + to_string(sz(p)) + "\n";
        for (int x : p) in += to_string(x) + " ";
        map<int, bool> memo;
        function<bool(int)> ganha = [&](int x) {
            if (memo.count(x)) return memo[x];
            bool r = false;
            for (int q : p) if (q <= x && !ganha(x - q)) r = true;
            return memo[x] = r;
        };
        string esp;
        for (int x = 1; x <= n; x++) esp += ganha(x) ? 'W' : 'L';
        assert(roda(in + "\n") == esp + "\n");
    }
}
