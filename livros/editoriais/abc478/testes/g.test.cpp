// Problema G: contra todos os pares, com o fecho achado aresta por aresta
// (N <= 7). Depois, N = 300 com todos os pares e casos com N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

string entrada(ll p, ll q, const vector<Pt>& v) {
    string e = to_string(v.size()) + " " + to_string(p) + " " +
               to_string(q) + "\n";
    for (Pt a : v) e += to_string(a.x) + " " + to_string(a.y) + "\n";
    return e;
}

vector<Pt> todos_os_pares(ll p, ll q, const vector<Pt>& v) {
    vector<Pt> c;
    for (size_t i = 0; i < v.size(); i++)
        for (size_t j = i + 1; j < v.size(); j++)
            c.push_back(v[i] * q + v[j] * p);
    return c;
}

string fracao(ll dobro, ll p, ll q) {
    ll den = 2 * (p + q) * (p + q), g = __gcd(dobro, den);
    return to_string(dobro / g) + " " + to_string(den / g) + "\n";
}

// Dobro da área do fecho: (a, b) é uma aresta se nenhum ponto está à
// direita dela nem, na mesma reta, fora do segmento.
ll dobro_da_area(const vector<Pt>& c) {
    ll soma = 0;
    for (Pt a : c)
        for (Pt b : c) {
            bool aresta = !(a == b);
            for (Pt o : c) {
                ll x = cross(b - a, o - a);
                Pt u = a - o, w = b - o;
                if (x < 0 || (x == 0 && u.x * w.x + u.y * w.y > 0))
                    aresta = false;
            }
            if (aresta) soma += cross(a, b);
        }
    return soma;
}

int main() {
    mt19937 rng(478);
    auto sorteia = [&](int n, int lim) {
        vector<Pt> v(n);
        for (Pt& a : v) {
            a.x = (int)(rng() % (2 * lim + 1)) - lim;
            a.y = (int)(rng() % (2 * lim + 1)) - lim;
        }
        return v;
    };
    for (int caso = 0; caso < 6000; caso++) {
        ll q = 2 + rng() % 9, p = 1 + rng() % (q - 1);
        int lims[] = {1, 3, 20};
        vector<Pt> v = sorteia(2 + rng() % 6, lims[caso % 3]);
        vector<Pt> c = todos_os_pares(p, q, v);
        sort(c.begin(), c.end());  // sem repetidos, para não somar 2 vezes
        c.erase(unique(c.begin(), c.end()), c.end());
        assert(roda(entrada(p, q, v)) == fracao(dobro_da_area(c), p, q));
    }
    for (int caso = 0; caso < 20; caso++) {
        vector<Pt> v = sorteia(300, 10000000);
        vector<Pt> h = fecho(todos_os_pares(9, 10, v));
        ll dobro = 0;
        for (size_t i = 0; i < h.size(); i++)
            dobro += cross(h[i], h[(i + 1) % h.size()]);
        assert(roda(entrada(9, 10, v)) == fracao(dobro, 9, 10));
    }

    // Só os 4 cantos, repetidos: o fecho é o quadrado inteiro.
    int n = 100000;
    const ll L = 10000000;
    vector<Pt> cantos = {{-L, -L}, {L, -L}, {L, L}, {-L, L}}, v;
    for (int i = 0; i < n; i++) v.push_back(cantos[i % 4]);
    assert(roda(entrada(9, 10, v)) == "400000000000000 1\n");

    // N vértices de um polígono convexo: os fechos têm tamanho máximo.
    vector<Pt> passos;
    for (ll x = -240; x <= 240; x++)
        for (ll y = -240; y <= 240; y++)
            if (x * x + y * y <= 240 * 240 && __gcd(abs(x), abs(y)) == 1)
                passos.push_back({x, y});
    sort(passos.begin(), passos.end(), [](Pt a, Pt b) {
        return atan2(a.y, a.x) < atan2(b.y, b.x);
    });
    assert((int)passos.size() >= n);
    v.clear();
    Pt atual = {0, 5000000};
    for (int i = 0; i < n; i++) {
        v.push_back(atual);
        assert(abs(atual.x) <= L && abs(atual.y) <= L);
        atual = atual + passos[i];
    }
    assert((int)fecho(v).size() == n);
    for (int vez = 0; vez < 2; vez++) {  // em ordem e embaralhados
        auto t0 = chrono::steady_clock::now();
        roda(entrada(1, 10, v));
        double seg = chrono::duration<double>(
            chrono::steady_clock::now() - t0).count();
        cerr << "N maximo: " << seg << " s\n";
        assert(seg < 4);
        shuffle(v.begin(), v.end(), rng);
    }
}
