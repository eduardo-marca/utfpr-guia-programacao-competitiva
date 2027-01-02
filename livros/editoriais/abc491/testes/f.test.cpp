// Problema F: contra o cálculo de todos os X_k, com valores pequenos e com
// valores enormes em intervalos curtos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937_64 rng(1);
    string e, certo;
    const int casos = 60000;
    for (int caso = 0; caso < casos; caso++) {
        // tetos diferentes para cada coeficiente, de 1 a 10^9
        auto sorteia = [&](ll maximo) {
            ll teto = 1;
            for (int z = rng() % 10; z > 0; z--) teto *= 10;
            return (ll)(rng() % min(teto, maximo)) + 1;
        };
        ll maximo = caso % 2 ? 30 : 1000000000;
        ll a = sorteia(maximo), b = sorteia(maximo);
        ll c = sorteia(maximo), d = sorteia(maximo), l = sorteia(maximo);
        ll r = min(l + (ll)(rng() % 200), 1000000000LL);
        set<ll> vistos;
        for (ll k = l; k <= r; k++) vistos.insert((a * k + b) / (c * k + d));
        for (ll v : {a, b, c, d, l, r}) e += to_string(v) + " ";
        e += "\n";
        certo += to_string(vistos.size()) + "\n";
    }
    assert(roda(to_string(casos) + "\n" + e) == certo);
    // Contar só os extremos erra: no segundo exemplo, algum valor é pulado.
    auto x = [](ll k) { return (87 * k + 23) / (k + 42); };
    assert(x(12) == 19 && x(83) == 57);  // 57 - 19 + 1 = 39, mas são 38
}
