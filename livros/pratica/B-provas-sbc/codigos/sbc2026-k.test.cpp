// Contra todas as retiradas que ainda não atendem às metas.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-k.cpp"
#undef main

int main() {
    assert(roda("2\n5 5\n1 10\n") == "-1\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 2000; rep++) {
        int n = al(1, 4), ruim = -1;               // maior retirada que falha
        vi c(n), k(n), x(n, 0);
        string e = to_string(n) + "\n";
        for (int& a : c) a = al(1, 5), e += to_string(a) + " ";
        e += "\n";
        for (int& a : k) a = al(1, 4), e += to_string(a) + " ";
        e += "\n";
        while (true) {
            bool ok = true;
            for (int i = 0; i < n; i++) ok &= x[i] >= k[i];
            if (!ok) ruim = max(ruim, accumulate(all(x), 0));
            int i = 0;
            while (i < n && x[i] == c[i]) x[i++] = 0;
            if (i == n) break;
            x[i]++;
        }
        int r = ruim == accumulate(all(c), 0) ? -1 : ruim + 1;
        assert(roda(e) == to_string(r) + "\n");
    }
}
