// Problema F: contra a multiplicação direta de todos os restos alcançados
// por todos os divisores de N; depois, casos grandes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

string bruta(int n, int m) {
    vector<int> div, resp(m, -1);
    for (int d = 1; d <= n; d++)
        if (n % d == 0) div.push_back(d);
    set<int> s{1 % m};  // restos dos divisores de N^(t-1)
    for (int t = 1; t <= m + 1; t++) {
        set<int> prox;
        for (int r : s)
            for (int d : div) prox.insert(r * d % m);
        for (int r : prox)
            if (resp[r] == -1) resp[r] = t;
        s = prox;
    }
    string saida;
    for (int r : resp) saida += to_string(r) + "\n";
    return saida;
}

int main() {
    for (int n = 1; n <= 150; n++)
        for (int m = 1; m <= 25; m++)
            assert(roda(to_string(n) + " " + to_string(m) + "\n") ==
                   bruta(n, m));
    for (auto [n, m] : {pair{5040, 211}, {720720, 503}, {4096, 509}})
        assert(roda(to_string(n) + " " + to_string(m) + "\n") == bruta(n, m));

    // Casos grandes: muitos divisores, potência de 2, primo e quadrado de
    // primo. Mostra a maior resposta e o tempo de cada um.
    auto maior = [&](long long n, int m) {
        auto ini = chrono::steady_clock::now();
        istringstream s(roda(to_string(n) + " " + to_string(m) + "\n"));
        double seg = chrono::duration<double>(chrono::steady_clock::now() -
                                              ini).count();
        int x, mx = -1, linhas = 0;
        while (s >> x) mx = max(mx, x), linhas++;
        assert(linhas == m);
        cerr << n << ' ' << m << ": max " << mx << ", " << seg << " s\n";
        return mx;
    };
    for (int m : {400000, 399989}) {
        maior(97821761637600, m);
        maior(1LL << 46, m);
        maior(99999999999973, m);
        maior(9999991LL * 9999991, m);
        int mx = maior(2, m);
        if (m == 399989) assert(mx == 399987);  // citado no editorial
    }
}
