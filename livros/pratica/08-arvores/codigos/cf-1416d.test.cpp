// Compara com uma busca por consulta.
#include "scripts/teste_solucao.hpp"
#include "cf-1416d.cpp"
#undef main

int main() {
    mt19937 rng(1416);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 7 + 2, q = rng() % 12 + 1;
        vector<pii> e;
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++)
                if (rng() % 3 == 0) e.push_back({a, b});
        if (e.empty()) e.push_back({0, 1});
        vi p(n), viva(sz(e), 1);
        iota(all(p), 1), shuffle(all(p), rng);
        ostringstream in, out;
        in << n << " " << sz(e) << " " << q << "\n";
        for (int v : p) in << v << " ";
        for (auto [a, b] : e) in << a + 1 << " " << b + 1 << "\n";
        while (q--) {
            int i = rng() % sz(e);
            if (rng() % 2 && viva[i]) {
                viva[i] = 0, in << "2 " << i + 1 << "\n";
                continue;
            }
            int s = rng() % n;
            in << "1 " << s + 1 << "\n";
            vi vis(n, 0);
            vis[s] = 1;
            for (int k = 0; k < n; k++)
                for (int j = 0; j < sz(e); j++)
                    if (auto [a, b] = e[j]; viva[j] && vis[a] != vis[b])
                        vis[a] = vis[b] = 1;
            int m = s;
            for (int v = 0; v < n; v++)
                if (vis[v] && p[v] > p[m]) m = v;
            out << p[m] << "\n";
            p[m] = 0;
        }
        assert(roda(in.str()) == out.str());
    }
}
