// Contra todas as divisões das ruas, com o valor por hora em cada L/H.
#include "scripts/teste_solucao.hpp"
#include "final2025-c.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    assert(roda("2 7 9\n3 4 10\n2 2 8\n") == "68 3\n");
    assert(roda("2 15 10\n1 4 10\n5 2 8\n") == "*\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 2000; rep++) {
        int n = al(1, 4), s = al(1, 6), k = al(1, 12);
        string e = lin(vi{n, s, k});
        vi h(n), l(n), u(n), q(n);
        for (int i = 0; i < n; i++) {
            h[i] = al(1, 5), l[i] = al(1, 6), u[i] = al(l[i], 8);
            e += lin(vi{h[i], l[i], u[i]});
        }
        ll mn = -1, md = 1;
        function<void(int, int)> f = [&](int i, int falta) {
            if (i < n) {
                for (q[i] = 0; q[i] <= falta && q[i] * h[i] <= k; q[i]++)
                    f(i + 1, falta - q[i]);
                return;
            }
            if (falta) return;
            ll horas = 0, p = 0, d = 1;            // maior L/H dos contratados
            for (int j = 0; j < n; j++) if (q[j]) {
                horas += q[j] * h[j];
                if (l[j] * d > p * h[j]) p = l[j], d = h[j];
            }
            for (int j = 0; j < n; j++) if (q[j] && u[j] * d < p * h[j]) return;
            if (mn < 0 || horas * p * md < mn * d) mn = horas * p, md = d;
        };
        f(0, s);
        ll g = mn < 0 ? 1 : __gcd(mn, md);
        assert(roda(e) == (mn < 0 ? "*\n" : to_string(mn / g) + " " +
                                            to_string(md / g) + "\n"));
    }
}
