// Compara com a BFS sobre todos os estados (vetor, tipos) alcançáveis.
#include "scripts/teste_solucao.hpp"
#include "cf-1365b.cpp"
#undef main

int main() {
    mt19937 rng(1365);
    string in, esp;
    int c = 0;
    for (int t = 0; t < 300; t++) {
        int n = rng() % 5 + 1;
        vector<pii> s(n);                   // (valor, tipo)
        for (auto& [v, ty] : s) v = rng() % 4, ty = rng() % 2;
        if (t % 3 == 0) for (auto& [v, ty] : s) ty = t % 2;   // um tipo só
        set<vector<pii>> vis = {s};
        vector<vector<pii>> fila = {s};
        bool ok = false;
        for (int i = 0; i < sz(fila); i++) {
            auto u = fila[i];
            bool ord = true;
            for (int j = 0; j + 1 < n; j++) ord &= u[j].first <= u[j + 1].first;
            ok |= ord;
            for (int x = 0; x < n; x++)
                for (int y = x + 1; y < n; y++)
                    if (u[x].second != u[y].second) {
                        auto w = u;
                        swap(w[x], w[y]);
                        if (vis.insert(w).second) fila.push_back(w);
                    }
        }
        in += to_string(n) + "\n";
        for (auto [v, ty] : s) in += to_string(v) + " ";
        in += "\n";
        for (auto [v, ty] : s) in += to_string(ty) + " ";
        in += "\n", c++;
        esp += ok ? "Yes\n" : "No\n";
    }
    assert(roda(to_string(c) + "\n" + in) == esp);
}
