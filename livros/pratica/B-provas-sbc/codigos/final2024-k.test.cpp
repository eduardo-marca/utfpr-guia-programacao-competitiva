// Contra todas as strings de até 10 bits.
#include "scripts/teste_solucao.hpp"
#include "final2024-k.cpp"
#undef main

int main() {
    for (int n = 2; n <= 10; n++)
        for (int k = 2; k <= n; k++) {
            auto texto = [&](int m) {
                string s;
                for (int i = 0; i < n; i++) s += '0' + (m >> i & 1);
                return s;
            };
            vi boas;
            for (int m = 0; m < 1 << n; m++) {
                string s = texto(m);
                if (s.find(string(k, '0')) == string::npos &&
                    s.find(string(k, '1')) == string::npos) boas.push_back(m);
            }
            for (int m = 0; m < 1 << n; m++) {
                int r = n;
                for (int b : boas) r = min(r, __builtin_popcount(b ^ m));
                istringstream in(roda(to_string(k) + " " + texto(m) + "\n"));
                int q, t = 0;
                string s;
                in >> q >> s;
                for (int i = 0; i < n; i++) t |= (s[i] - '0') << i;
                assert(q == r && __builtin_popcount(t ^ m) == r);
                assert(sz(s) == n && count(all(boas), t));
            }
        }
}
