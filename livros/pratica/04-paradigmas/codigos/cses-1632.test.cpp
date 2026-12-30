// Compara com a força bruta: cada filme vai para uma das k pessoas ou
// para ninguém, (k + 1)^n atribuições.
#include "scripts/teste_solucao.hpp"
#include "cses-1632.cpp"
#undef main

int n, k;
vector<pll> fs;  // {início, fim}

int bruta() {
    int melhor = 0, total = 1;
    for (int i = 0; i < n; i++) total *= k + 1;
    for (int c = 0; c < total; c++) {
        vi dono(n);
        int x = c, vistos = 0;
        for (int i = 0; i < n; i++) dono[i] = x % (k + 1), x /= k + 1;
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            if (dono[i] == k) continue;
            vistos++;
            for (int j = i + 1; j < n; j++)
                if (dono[j] == dono[i] && fs[i].first < fs[j].second &&
                    fs[j].first < fs[i].second)
                    ok = false;
        }
        if (ok) melhor = max(melhor, vistos);
    }
    return melhor;
}

// a ideia errada do texto: k vezes o guloso de uma pessoa, cada vez com
// os filmes que sobraram
int k_vezes(vector<pll> v, int pessoas) {
    int tot = 0;
    for (int p = 0; p < pessoas; p++) {
        sort(all(v), [](pll x, pll y) { return x.second < y.second; });
        vector<pll> resto;
        ll fim = LLONG_MIN;
        for (auto [a, b] : v)
            if (a >= fim) tot++, fim = b;
            else resto.push_back({a, b});
        v = resto;
    }
    return tot;
}

// outra ideia errada: cada filme vai para quem ficou livre mais CEDO
int mais_cedo(vector<pll> v, int pessoas) {
    sort(all(v), [](pll x, pll y) { return x.second < y.second; });
    multiset<ll> livre;
    for (int i = 0; i < pessoas; i++) livre.insert(0);
    int tot = 0;
    for (auto [a, b] : v) {
        if (*livre.begin() > a) continue;
        livre.erase(livre.begin()), livre.insert(b), tot++;
    }
    return tot;
}

int main() {
    // exemplo do texto: a resposta é 5
    assert(roda("6 2\n1 4\n2 3\n3 6\n4 7\n5 8\n6 9\n") == "5\n");
    n = 6, k = 2, fs = {{1, 4}, {2, 3}, {3, 6}, {4, 7}, {5, 8}, {6, 9}};
    assert(bruta() == 5);
    // contraexemplos do texto (k = 2)
    n = 3, k = 2, fs = {{1, 2}, {2, 3}, {1, 5}};
    assert(mais_cedo(fs, 2) == 2 && bruta() == 3);
    assert(roda("3 2\n1 2\n2 3\n1 5\n") == "3\n");
    n = 4, k = 2, fs = {{1, 5}, {2, 4}, {4, 8}, {5, 6}};
    assert(k_vezes(fs, 2) == 3 && bruta() == 4);
    assert(roda("4 2\n1 5\n2 4\n4 8\n5 6\n") == "4\n");
    mt19937 rng(1632);
    for (int t = 0; t < 2000; t++) {
        n = rng() % 6 + 1, k = rng() % 3 + 1;
        if (k > n) k = n;
        fs.assign(n, {0, 0});
        string in = to_string(n) + " " + to_string(k) + "\n";
        for (auto& [a, b] : fs) {
            a = rng() % 10 + 1, b = a + rng() % 5 + 1;
            in += to_string(a) + " " + to_string(b) + "\n";
        }
        assert(roda(in) == to_string(bruta()) + "\n");
    }
}
