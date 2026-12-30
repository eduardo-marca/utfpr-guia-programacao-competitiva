// Contra todas as escolhas de túneis, em todas as árvores até 7 nós.
#include "scripts/teste_solucao.hpp"
#include "final2026-e.cpp"
#undef main

int main() {
    int com = 0, sem = 0;
    for (int n = 2; n <= 7; n++) {
        vi pai(n + 1, 1);
        function<void(int)> gera = [&](int v) {
            if (v <= n) {
                for (pai[v] = 1; pai[v] < v; pai[v]++) gera(v + 1);
                return;
            }
            vi folha(n + 1, 1), e(n + 1, 0);
            for (int i = 2; i <= n; i++) folha[pai[i]] = 0;
            auto valido = [&]() {
                // Quem chega ao nó 1? Repete até não mudar.
                vector<bool> bom(n + 1, false);
                bom[1] = true;
                for (int r = 0; r < 2 * n; r++) {
                    for (int i = 2; i <= n; i++) if (bom[i]) bom[pai[i]] = true;
                    for (int i = 1; i <= n; i++) if (e[i] && bom[e[i]]) bom[i] = true;
                }
                set<int> dest;
                for (int i = 1; i <= n; i++) {
                    if (!folha[i]) { if (e[i]) return false; continue; }
                    int a = i;
                    while (a && a != e[i]) a = a == 1 ? 0 : pai[a];
                    if (!a || !bom[i] || !dest.insert(e[i]).second) return false;
                }
                return true;
            };
            function<bool(int)> tenta = [&](int i) {
                if (i > n) return valido();
                if (!folha[i]) return tenta(i + 1);
                for (int a = i;; a = pai[a]) {
                    e[i] = a;
                    if (tenta(i + 1)) return true;
                    if (a == 1) break;
                }
                e[i] = 0;
                return false;
            };
            bool existe = tenta(1);
            (existe ? com : sem)++;
            string s = to_string(n) + "\n";
            for (int i = 2; i <= n; i++) s += to_string(pai[i]) + " ";
            string r = roda(s);
            assert((r == "*\n") == !existe);
            if (!existe) return;
            istringstream in(r);
            for (int i = 1; i <= n; i++) in >> e[i];
            assert(valido());
        };
        gera(2);
    }
    assert(com == 94 && sem == 779);
}
