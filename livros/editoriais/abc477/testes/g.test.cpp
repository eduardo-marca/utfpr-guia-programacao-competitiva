// Problema G: árvores pequenas contra a contagem direta no caminho, e
// caminhos com N = Q = 2 * 10^5 em que a resposta tem fórmula.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = 2 + rng() % 11, q = 1 + rng() % 20, cores = 1 + rng() % n;
        int formato = rng() % 3;
        string ent = to_string(n) + " " + to_string(q) + "\n", esperado;
        vector<int> x(n + 1), pai(n + 1, 0), prof(n + 1, 0), nome(n + 1);
        iota(nome.begin(), nome.end(), 0);
        shuffle(nome.begin() + 1, nome.end(), rng);
        for (int i = 1; i <= n; i++) {
            x[i] = 1 + rng() % cores;
            ent += to_string(x[i]) + " ";
        }
        ent += "\n";
        for (int i = 2; i <= n; i++) {
            // Árvore aleatória, comprida (quase um caminho) ou estrela.
            int j = formato == 0 ? 1 + rng() % (i - 1)
                  : formato == 1 ? max<int>(1, i - 1 - rng() % 2) : 1;
            int v = nome[i], p = nome[j];
            pai[v] = p, prof[v] = prof[p] + 1;
            ent += to_string(min(v, p)) + " " + to_string(max(v, p)) + "\n";
        }
        for (int i = 0; i < q; i++) {
            int s = 1 + rng() % n, t = 1 + rng() % (n - 1);
            if (t >= s) t++;
            if (s > t) swap(s, t);
            int a = 1 + rng() % min(n, 4), b = a + rng() % (n - a + 1);
            ent += to_string(s) + " " + to_string(t) + " " + to_string(a) +
                   " " + to_string(b) + "\n";
            map<int, int> freq;
            while (s != t) {
                if (prof[s] < prof[t]) swap(s, t);
                freq[x[s]]++;
                s = pai[s];
            }
            freq[x[s]]++;
            int total = 0;
            for (auto [y, f] : freq) total += a <= f && f <= b;
            esperado += to_string(total) + "\n";
        }
        assert(roda(ent) == esperado);
    }

    // Árvore em forma de caminho, com raiz na ponta ou no meio, e valores
    // 1, 2, ..., k, 1, 2, ..., k, ...: um trecho de tamanho t tem t % k
    // valores com frequência t / k + 1 e os outros com t / k.
    const int n = 200000;
    for (int raiz : {0, n / 2})
        for (int k : {1, 450, n}) {
            // rotulo[i]: rótulo do i-ésimo vértice do caminho.
            vector<int> rotulo(n), x(n + 1);
            for (int i = 0; i < n; i++) rotulo[i] = (i + n - raiz) % n + 1;
            for (int i = 0; i < n; i++) x[rotulo[i]] = i % k + 1;
            string ent = to_string(n) + " " + to_string(n) + "\n", esperado;
            for (int i = 1; i <= n; i++) ent += to_string(x[i]) + " ";
            ent += "\n";
            auto par = [&](int u, int v) {
                ent += to_string(min(u, v)) + " " + to_string(max(u, v));
            };
            for (int i = 0; i + 1 < n; i++)
                par(rotulo[i], rotulo[i + 1]), ent += "\n";
            for (int i = 0; i < n; i++) {
                int s = rng() % n, t = rng() % (n - 1);
                if (t >= s) t++;
                int tam = abs(s - t) + 1;
                int a = max<int>(1, tam / k + int(rng() % 3) - 1);
                int b = min<int>(n, a + rng() % 2);
                par(rotulo[s], rotulo[t]);
                ent += " " + to_string(a) + " " + to_string(b) + "\n";
                int f = tam / k, total = 0;
                if (a <= f + 1 && f + 1 <= b) total += tam % k;
                if (f >= 1 && a <= f && f <= b) total += k - tam % k;
                esperado += to_string(total) + "\n";
            }
            assert(roda(ent) == esperado);
        }
}
