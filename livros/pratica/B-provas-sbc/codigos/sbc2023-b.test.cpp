// Contra uma BFS em todas as permutações alcançáveis.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-b.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62811);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(1, 6);
        static map<int, map<vi, int>> memo;
        auto& dist = memo[n];
        if (dist.empty()) {
            vi id(n);
            iota(all(id), 1);
            dist[id] = 0;
            vector<vi> fila = {id};
            for (int i = 0; i < sz(fila); i++)
                for (int s = 0; s < 1 << n; s++) {   // quem vem da esquerda
                    vi a = fila[i], b;
                    int e = 0, d = __builtin_popcount(s);
                    for (int j = 0; j < n; j++)
                        b.push_back(s >> j & 1 ? a[e++] : a[d++]);
                    if (dist.emplace(b, dist[a] + 1).second) fila.push_back(b);
                }
        }
        vi p(n);
        iota(all(p), 1);
        shuffle(all(p), rng);
        assert(roda(to_string(n) + "\n" + lin(p)) == to_string(dist[p]) + "\n");
    }
}
