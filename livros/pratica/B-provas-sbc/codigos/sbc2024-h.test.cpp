// Verifica M: combina com a mensagem e tem um divisor possível.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-h.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

vll completa(const string& s) {            // todos os valores possíveis
    vll r = {0};
    for (char c : s) {
        vll t;
        for (ll x : r) {
            if (c != '1') t.push_back(2 * x);
            if (c != '0') t.push_back(2 * x + 1);
        }
        r = t;
    }
    return r;
}

int main() {
    mt19937 rng(62848);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 2000; rep++) {
        string m, n;
        for (int i = al(1, 9); i--;) m += "01**"[al(0, 3)];
        for (int i = al(1, 5); i--;) n += "01*1"[al(0, 3)];
        vll vm = completa(m), vn = completa(n);
        bool existe = false;
        for (ll a : vm) for (ll b : vn) existe |= b && a % b == 0;
        if (!existe) continue;             // o enunciado garante que existe
        string r = roda(m + "\n" + n);
        r.pop_back();
        assert(sz(r) == sz(m));
        for (int i = 0; i < sz(m); i++) assert(m[i] == '*' || m[i] == r[i]);
        bool ok = false;
        for (ll b : vn) ok |= b && stoll(r, nullptr, 2) % b == 0;
        assert(ok);
    }
}
