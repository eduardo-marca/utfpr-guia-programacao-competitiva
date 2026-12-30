// Contra a conversão em todas as bases.
#include "scripts/teste_solucao.hpp"
#include "final2023-f.cpp"
#undef main

int main() {
    for (int n = 2; n <= 3000; n++) {
        string r;
        for (int b = 2; b <= n; b++) {
            vi d;
            for (int x = n; x; x /= b) d.push_back(x % b);
            if (d == vi(d.rbegin(), d.rend()))
                r += (r.empty() ? "" : " ") + to_string(b);
        }
        assert(roda(to_string(n)) == (r.empty() ? "*" : r) + "\n");
    }
}
