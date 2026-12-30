// Contra todos os cortes, em todas as barras até 25 x 25.
#include "scripts/teste_solucao.hpp"
#include "final2026-j.cpp"
#undef main

int main() {
    auto bom = [](ll a, ll b, ll r, ll c) {
        set<ll> s = {r * c, r * (b - c), (a - r) * c, (a - r) * (b - c)};
        return r >= 1 && r < a && c >= 1 && c < b && sz(s) == 4;
    };
    for (int a = 2; a <= 25; a++)
        for (int b = 2; b <= 25; b++) {
            bool existe = false;
            for (int r = 1; r < a; r++)
                for (int c = 1; c < b; c++) existe |= bom(a, b, r, c);
            string s = roda(to_string(a) + " " + to_string(b));
            assert((s == "*\n") == !existe);
            if (!existe) continue;
            istringstream in(s);
            ll r, c;
            in >> r >> c;
            assert(bom(a, b, r, c));
        }
}
