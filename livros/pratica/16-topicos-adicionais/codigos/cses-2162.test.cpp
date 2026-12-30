// Compara com a simulação num vetor (apagando posições) e confere que a
// última criança é a do Josephus da apostila.
#include "scripts/teste_solucao.hpp"
#include "cses-2162.cpp"
#undef main
#include "capitulos/16-topicos-adicionais/codigos/josephus.cpp"

int main() {
    assert(roda("7\n") == "2 4 6 1 5 3 7\n");
    for (int n = 1; n <= 200; n++) {
        vi v(n);
        iota(all(v), 1);
        string esp;
        int i = 0;
        while (!v.empty()) {
            i = (i + 1) % sz(v);
            esp += to_string(v[i]) + (sz(v) == 1 ? "\n" : " ");
            v.erase(v.begin() + i);
            if (!v.empty()) i %= sz(v);
        }
        string out = roda(to_string(n) + "\n");
        assert(out == esp);
        istringstream s(out);
        int x, ult = 0;
        while (s >> x) ult = x;
        assert(ult == josephus2(n) + 1);
    }
}
