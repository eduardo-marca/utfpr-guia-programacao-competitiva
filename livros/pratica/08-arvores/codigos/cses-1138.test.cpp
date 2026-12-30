// Compara com subir pelos pais a cada consulta.
#include "scripts/teste_solucao.hpp"
#include "cses-1138.cpp"
#undef main
#include "arvore-aleatoria.hpp"

int main() {
    assert(roda("5 3\n4 2 5 2 1\n1 2\n1 3\n3 4\n3 5\n2 4\n1 3 2\n2 4\n") ==
           "11\n8\n");
    mt19937 rng(1138);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 1, q = rng() % 10 + 1;
        auto e = arvore_aleatoria(n, rng);
        vector<vi> adj(n + 1);
        vll val(n + 1);
        string in = to_string(n) + " " + to_string(q) + "\n";
        for (int v = 1; v <= n; v++)
            val[v] = rng() % 1000000000 + 1, in += to_string(val[v]) + " ";
        in += "\n";
        for (auto [a, b] : e) {
            adj[a].push_back(b), adj[b].push_back(a);
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        vi pai(n + 1, 0), fila = {1};
        pai[1] = -1;
        for (int j = 0; j < sz(fila); j++)
            for (int v : adj[fila[j]])
                if (v != pai[fila[j]]) pai[v] = fila[j], fila.push_back(v);
        string esp;
        while (q--) {
            int s = rng() % n + 1;
            if (rng() % 2) {
                ll x = rng() % 1000000000 + 1;
                val[s] = x;
                in += "1 " + to_string(s) + " " + to_string(x) + "\n";
            } else {
                ll r = 0;
                for (int v = s; v != -1; v = pai[v]) r += val[v];
                esp += to_string(r) + "\n";
                in += "2 " + to_string(s) + "\n";
            }
        }
        assert(roda(in) == esp);
    }
}
