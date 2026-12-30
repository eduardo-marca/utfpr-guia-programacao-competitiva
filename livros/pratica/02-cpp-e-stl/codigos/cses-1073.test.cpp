// Compara com a força bruta (cada cubo em cada torre possível).
#include "scripts/teste_solucao.hpp"
#include "cses-1073.cpp"
#undef main

int melhor;
void bruta(const vi& a, int i, vi& topos) {
    if (sz(topos) >= melhor) return;
    if (i == sz(a)) { melhor = sz(topos); return; }
    for (int j = 0; j < sz(topos); j++)  // índice: a recursão faz push_back
        if (topos[j] > a[i]) {
            int old = topos[j];
            topos[j] = a[i], bruta(a, i + 1, topos), topos[j] = old;
        }
    topos.push_back(a[i]), bruta(a, i + 1, topos), topos.pop_back();
}

int main() {
    // exemplo do texto: 4 torres (topos finais 1, 2, 4, 6)
    assert(roda("7\n5 3 4 1 4 2 6\n") == "4\n");
    // o guloso do texto que usa a torre de MAIOR topo erra em 4 5 3 4
    {
        vi a = {4, 5, 3, 4};
        multiset<int> t;
        for (int k : a) {
            auto it = t.upper_bound(k);
            if (it != t.end()) t.erase(prev(t.end()));
            t.insert(k);
        }
        vi tp;
        melhor = INT_MAX, bruta(a, 0, tp);
        assert(sz(t) == 3 && melhor == 2 && roda("4\n4 5 3 4\n") == "2\n");
    }
    mt19937 rng(1073);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 9 + 1;
        vi a(n);
        string in = to_string(n) + "\n";
        for (int& x : a) x = rng() % 7 + 1, in += to_string(x) + " ";
        vi tp;
        melhor = INT_MAX, bruta(a, 0, tp);
        assert(roda(in + "\n") == to_string(melhor) + "\n");
        // o texto: o mínimo de torres é a maior subsequência não
        // decrescente (O(n^2) aqui)
        vi d(n, 1);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                if (a[j] <= a[i]) d[i] = max(d[i], d[j] + 1);
        assert(*max_element(all(d)) == melhor);
    }
}
