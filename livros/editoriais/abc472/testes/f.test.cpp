// Problema F: polígonos convexos aleatórios contra a divisão em
// triângulos a partir de u, em todas as diagonais e nos dois sentidos; e
// um polígono com N = 3 * 10^4. Os exemplos oficiais têm a saída em
// f-N.resposta, e não em .out, porque a comparação admite erro de 10^-6.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

typedef vector<pair<long long, long long>> Pontos;

long long cruz(pair<long long, long long> o, pair<long long, long long> a,
               pair<long long, long long> b) {
    return (a.first - o.first) * (b.second - o.second) -
           (a.second - o.second) * (b.first - o.first);
}

// Fecho convexo estrito, em sentido anti-horário.
Pontos fecho(Pontos p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    Pontos h;
    for (int lado = 0; lado < 2; lado++) {
        size_t base = h.size();
        for (auto& x : p) {
            while (h.size() >= base + 2 &&
                   cruz(h[h.size() - 2], h.back(), x) <= 0)
                h.pop_back();
            h.push_back(x);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}

void confere(const Pontos& p, const vector<pair<int, int>>& perguntas) {
    int n = p.size();
    string ent = to_string(n) + " " + to_string(perguntas.size()) + "\n";
    for (auto [x, y] : p) ent += to_string(x) + " " + to_string(y) + "\n";
    for (auto [u, v] : perguntas)
        ent += to_string(u + 1) + " " + to_string(v + 1) + "\n";
    istringstream saida(roda(ent));
    for (auto [u, v] : perguntas) {
        // Média dos centroides dos triângulos, medida a partir de u.
        long double area = 0, cx = 0, cy = 0;
        for (int i = (u + 1) % n; i != v; i = (i + 1) % n) {
            int j = (i + 1) % n;
            long double a = cruz(p[u], p[i], p[j]);
            assert(a > 0);
            area += a;
            cx += a * (p[i].first + p[j].first - 2 * p[u].first) / 3;
            cy += a * (p[i].second + p[j].second - 2 * p[u].second) / 3;
        }
        cx = p[u].first + cx / area;
        cy = p[u].second + cy / area;
        long double x, y;
        assert(saida >> x >> y);
        assert(fabsl(x - cx) <= 1e-7L && fabsl(y - cy) <= 1e-7L);
    }
}

int main() {
    for (string ex : {"1", "2"}) {
        string base = "editoriais/abc472/testes/f-" + ex;
        ifstream ent(base + ".in"), oficial(base + ".resposta");
        stringstream texto;
        texto << ent.rdbuf();
        istringstream saida(roda(texto.str()));
        long double a, b;
        int lidos = 0;
        while (oficial >> a) {
            assert(saida >> b && fabsl(a - b) <= 1e-9L);
            lidos++;
        }
        assert(lidos == (ex == "1" ? 8 : 20) && !(saida >> b));
    }

    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int raio = caso % 3 == 0 ? 5 : caso % 3 == 1 ? 100 : 500000;
        // Metade dos casos fica num canto, longe da origem.
        int cx = caso % 2 && raio < 500000 ? 500000 - raio : 0;
        Pontos p(4 + rng() % 20);
        for (auto& [x, y] : p) {
            x = (int)(rng() % (2 * raio + 1)) - raio + cx;
            y = (int)(rng() % (2 * raio + 1)) - raio - cx;
        }
        p = fecho(p);
        int n = p.size();
        if (n < 4) continue;
        rotate(p.begin(), p.begin() + rng() % n, p.end());
        vector<pair<int, int>> perguntas;
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (u != v && (u + 1) % n != v && (v + 1) % n != u)
                    perguntas.push_back({u, v});
        confere(p, perguntas);
    }

    // N = 3 * 10^4: lados com direções primitivas, em ordem de ângulo.
    vector<pair<int, int>> dir;
    for (int x = 0; x <= 200; x++)
        for (int y = 1; y <= 200; y++)
            if (gcd(x, y) == 1) dir.push_back({x, y});
    sort(dir.begin(), dir.end(), [](auto a, auto b) {
        return make_pair(a.first + a.second, a) <
               make_pair(b.first + b.second, b);
    });
    dir.resize(7500);
    vector<pair<int, int>> lados;
    for (auto [x, y] : dir) {
        lados.push_back({x, y});
        lados.push_back({-y, x});
        lados.push_back({-x, -y});
        lados.push_back({y, -x});
    }
    sort(lados.begin(), lados.end(), [](auto a, auto b) {
        return atan2l(a.second, a.first) < atan2l(b.second, b.first);
    });
    Pontos p;
    long long x = 0, y = 0, minx = 0, miny = 0, maxx = 0, maxy = 0;
    for (auto [dx, dy] : lados) {
        p.push_back({x, y});
        x += dx, y += dy;
        minx = min(minx, x), maxx = max(maxx, x);
        miny = min(miny, y), maxy = max(maxy, y);
    }
    assert(p.size() == 30000 && maxx - minx <= 1000000 &&
           maxy - miny <= 1000000);
    // Encosta no canto (5 * 10^5, 5 * 10^5), o pior para a precisão.
    for (auto& [a, b] : p) a += 500000 - maxx, b += 500000 - maxy;
    vector<pair<int, int>> perguntas;
    for (int i = 0; i < 30000; i++)
        perguntas.push_back({i, (i + 2) % 30000});
    for (int i = 0; i < 300; i++) {
        int u = rng() % 30000, v = (u + 2 + rng() % 29997) % 30000;
        perguntas.push_back({u, v});
    }
    confere(p, perguntas);
}
