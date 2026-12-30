// Compara com a recursão que testa cada palavra em cada posição.
#include "scripts/teste_solucao.hpp"
#include "cses-1731.cpp"
#undef main

int main() {
    assert(roda("ababc\n4\nab\nabab\nc\ncb\n") == "2\n");
    mt19937 rng(1731);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 10 + 1;
        string s(n, 'a');
        for (char& c : s) c = 'a' + rng() % 2;
        set<string> ws;
        int k = rng() % 5 + 1;
        while (sz(ws) < k) {
            string w(rng() % 3 + 1, 'a');
            for (char& c : w) c = 'a' + rng() % 2;
            ws.insert(w);
        }
        string in = s + "\n" + to_string(sz(ws)) + "\n";
        for (auto& w : ws) in += w + "\n";
        function<ll(int)> f = [&](int i) -> ll {
            if (i == n) return 1;
            ll r = 0;
            for (auto& w : ws)
                if (s.compare(i, sz(w), w) == 0 && i + sz(w) <= n) r += f(i + sz(w));
            return r;
        };
        assert(roda(in) == to_string(f(0) % 1000000007) + "\n");
    }
}
