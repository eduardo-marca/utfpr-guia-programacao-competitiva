// Contra a BFS nos perfis, para todos os pares de até 12 letras.
#include "scripts/teste_solucao.hpp"
#include "final2026-m.cpp"
#undef main

map<string, int> alcanca(const string& s) {
    map<string, int> d = {{s, 0}};
    vector<string> fila = {s};
    for (int i = 0; i < sz(fila); i++) {
        string t = fila[i];
        for (int a = 0; a < sz(t); a++) {
            int b = a + 1;
            while (b < sz(t) && t[b] == 'U') b++;
            if (t[a] != 'D' || b == a + 1 || b == sz(t)) continue;
            string u = t;
            u.erase(a, 1);
            u.insert(b - 1, "D");        // D U^k D vira U^k D D
            if (d.insert({u, d[t] + 1}).second) fila.push_back(u);
        }
    }
    return d;
}

int main() {
    for (int n = 1; n <= 6; n++) {
        vector<string> ps;
        function<void(string, int, int)> gera = [&](string s, int u, int d) {
            if (d == n) { ps.push_back(s); return; }
            if (u < n) gera(s + 'U', u + 1, d);
            if (d < u) gera(s + 'D', u, d + 1);
        };
        gera("", 0, 0);
        vector<map<string, int>> al;
        for (auto& p : ps) al.push_back(alcanca(p));
        for (int i = 0; i < sz(ps); i++)
            for (int j = 0; j < sz(ps); j++) {
                int r = INT_MAX;
                for (auto& [t, c] : al[i])
                    if (al[j].count(t)) r = min(r, c + al[j][t]);
                assert(roda(ps[i] + "\n" + ps[j]) == to_string(r) + "\n");
            }
    }
}
