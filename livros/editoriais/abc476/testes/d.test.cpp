// Problema D: casos pequenos contra uma busca em todas as ordens de compra e
// todas as formas de pagar; os exemplos do texto; e casos com
// N = M = 2 * 10^5 e resposta conhecida.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

struct Caso {
    long long k, x, y;
    vector<long long> a, b;
};

string resolve(const Caso& c) {
    string ent = to_string(c.a.size()) + " " + to_string(c.b.size()) + " " +
                 to_string(c.k) + "\n" + to_string(c.x) + " " +
                 to_string(c.y) + "\n";
    for (auto v : c.a) ent += to_string(v) + " ";
    ent += "\n";
    for (auto v : c.b) ent += to_string(v) + " ";
    return roda(ent + "\n");
}

int forca_bruta(const Caso& c) {
    int n = c.a.size(), total = n + c.b.size(), melhor = 0;
    set<tuple<int, long long, long long>> visto;
    vector<tuple<int, long long, long long>> pilha{{0, c.x, c.y}};
    while (!pilha.empty()) {
        auto estado = pilha.back();
        pilha.pop_back();
        if (!visto.insert(estado).second) continue;
        auto [comprados, um, ka] = estado;
        melhor = max(melhor, __builtin_popcount(comprados));
        for (int i = 0; i < total; i++) {
            if (comprados >> i & 1) continue;
            bool sobremesa = i < n;
            long long preco = sobremesa ? c.a[i] : c.b[i - n];
            // Entrega q notas de K e p de 1; o troco volta em notas de 1.
            for (long long q = 0; q <= ka; q++)
                for (long long p = 0; p <= (sobremesa ? um : 0); p++)
                    if (q * c.k + p >= preco)
                        pilha.push_back({comprados | 1 << i,
                                         um - p + q * c.k + p - preco, ka - q});
        }
    }
    return melhor;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        Caso c;
        c.k = 2 + rng() % 5;
        c.x = rng() % 7;
        c.y = rng() % 5;
        c.a.resize(1 + rng() % 3);
        c.b.resize(1 + rng() % 3);
        for (auto& v : c.a) v = 1 + rng() % 9;
        for (auto& v : c.b) v = 1 + rng() % 9;
        assert(resolve(c) == to_string(forca_bruta(c)) + "\n");
    }

    // Exemplos do texto: a ordem das compras importa, e o máximo de bebidas
    // nem sempre é o melhor.
    Caso ordem{10, 0, 1, {3}, {5}}, bebidas{10, 0, 1, {1, 1}, {10}};
    assert(forca_bruta(ordem) == 2 && resolve(ordem) == "2\n");
    assert(forca_bruta(bebidas) == 2 && resolve(bebidas) == "2\n");

    // Casos grandes: só há dinheiro para 7 sobremesas; e tudo no máximo.
    const int n = 200000;
    const long long G = 1000000000;
    vector<long long> caros(n, G);
    assert(resolve({G, 7 * G + 5, 0, caros, caros}) == "7\n");
    assert(resolve({G, 1000 * 1000 * G, G, caros, caros}) == "400000\n");
    assert(resolve({2, 0, G, caros, caros}) == "2\n");
}
