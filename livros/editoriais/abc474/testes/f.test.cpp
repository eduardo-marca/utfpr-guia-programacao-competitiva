// Problema F: contra uma busca em largura nas sequências (N <= 4), contra a
// simulação de cada valor final T (N <= 12), e casos máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

string entrada(const vector<int>& a) {
    string e = to_string(a.size()) + "\n";
    for (int x : a) e += to_string(x) + " ";
    return e + "\n";
}

// Aplica as operações de verdade, com valores até lim.
int largura(const vector<int>& ini, int lim) {
    map<vector<int>, int> dist{{ini, 0}};
    queue<vector<int>> fila;
    fila.push(ini);
    while (!fila.empty()) {
        const auto a = fila.front();
        fila.pop();
        const int d = dist[a], n = a.size();
        if (count(a.begin(), a.end(), a[0]) == n) return d;
        for (int i = 1; i <= n; i++) {
            auto b = a;
            for (int j = 1; j <= i; j++) b[j - 1] += i % j == 0;
            if (*max_element(b.begin(), b.end()) > lim) continue;
            if (dist.emplace(b, d + 1).second) fila.push(b);
        }
    }
    return -1;
}

// Para cada T, do maior índice ao menor, a operação i é a única que ainda
// pode completar A_i. O menor T válido, se existe, não passa da soma de A
// quando N <= 12, porque ali todo coeficiente positivo de T vale 1.
long long simula(const vector<int>& ini) {
    const int n = ini.size();
    const int lim = accumulate(ini.begin(), ini.end(), 0);
    for (int T = *max_element(ini.begin(), ini.end()); T <= lim; T++) {
        auto a = ini;
        long long total = 0;
        bool ok = true;
        for (int i = n; i >= 1 && ok; i--) {
            const int x = T - a[i - 1];
            if (x < 0) ok = false;
            for (int j = 1; j <= i; j++)
                if (i % j == 0) a[j - 1] += x;
            total += x;
        }
        if (ok) return total;
    }
    return -1;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 300; caso++) {
        vector<int> a(1 + rng() % 4);
        for (int& x : a) x = 1 + rng() % 3;
        const int lim = accumulate(a.begin(), a.end(), 0);
        assert(roda(entrada(a)) == to_string(largura(a, lim)) + "\n");
    }

    int possiveis = 0;
    for (int caso = 0; caso < 20000; caso++) {
        const int n = 1 + rng() % 12;
        vector<int> a(n);
        if (caso % 2) {
            for (int& x : a) x = 1 + rng() % 6;
        } else {  // parte de um final possível e desfaz operações
            fill(a.begin(), a.end(), 40);
            for (int i = 1; i <= n; i++) {
                const int x = rng() % 4;
                for (int j = 1; j <= i; j++)
                    if (i % j == 0) a[j - 1] -= x;
            }
        }
        const long long r = simula(a);
        possiveis += r >= 0;
        assert(roda(entrada(a)) == to_string(r) + "\n");
    }
    assert(possiveis >= 10000);

    // Com N = 94, o T ótimo pode ser maior que o maior elemento de A.
    {
        const int n = 94, T = 100;
        vector<int> coef(n + 1, 1), a(n, T);
        for (int i = n; i >= 1; i--)
            for (int m = 2 * i; m <= n; m += i) coef[i] -= coef[m];
        assert(coef[1] == 1);
        for (int i = 1; i <= n; i++) {
            const int x = i == 1 ? -1 : max(0, -coef[i]);
            for (int j = 1; j <= i; j++)
                if (i % j == 0) a[j - 1] -= x;
        }
        assert(*max_element(a.begin(), a.end()) == T && a[0] >= 1);
        assert(roda(entrada(a)) == to_string(T + 1 - a[0]) + "\n");
        // Para N menor, todo coeficiente positivo vale 1 e vem de N/i = 1.
        int mertens = 1;
        for (int m = 2; m < n; m++) {
            int mu = 1, r = m;
            for (int p = 2; p <= r; p++) {
                if (r % p) continue;
                r /= p;
                mu = r % p ? -mu : 0;
            }
            mertens += mu;
            assert(mertens <= 0);
        }
    }

    // N máximo: tudo igual, e só o último elemento abaixo dos outros.
    const int n = 200000;
    vector<int> a(n, 1000000000);
    assert(roda(entrada(a)) == "0\n");
    for (int i = 1; i <= n; i++) a[i - 1] = n % i ? 1000000000 : 1;
    assert(roda(entrada(a)) == "999999999\n");
}
