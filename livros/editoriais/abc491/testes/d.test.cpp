// Problema D: contra a simulação direta, mais os casos extremos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

string forca_bruta(vector<ll> a, const vector<ll>& xs) {
    string s;
    for (ll x : xs) {
        ll soma = 0;
        for (ll& v : a) soma += v = max(v + x, 0LL);
        s += to_string(soma) + "\n";
    }
    return s;
}

string entrada(const vector<ll>& a, const vector<ll>& xs) {
    string e = to_string(a.size()) + "\n";
    for (ll v : a) e += to_string(v) + " ";
    e += "\n" + to_string(xs.size()) + "\n";
    for (ll x : xs) e += to_string(x) + "\n";
    return e;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int teto = caso % 2 ? 8 : 1000000;
        vector<ll> a(rng() % 8 + 1), xs(rng() % 12 + 1);
        for (ll& v : a) v = rng() % teto + 1;
        for (ll& x : xs) x = (ll)(rng() % (2 * teto + 1)) - teto;
        assert(roda(entrada(a, xs)) == forca_bruta(a, xs));
    }
    // Tudo no máximo: a última resposta é n * (10^6 + q * 10^6).
    const int n = 200000;
    vector<ll> a(n, 1000000), sobe(n, 1000000), desce(n, -1000000);
    string s = roda(entrada(a, sobe));
    string fim = to_string(n * (1000000 + n * 1000000LL)) + "\n";
    assert(fim == "40000200000000000\n");
    assert(s.substr(s.size() - fim.size()) == fim);
    string zeros;
    for (int i = 0; i < n; i++) zeros += "0\n";
    assert(roda(entrada(a, desce)) == zeros);
}
