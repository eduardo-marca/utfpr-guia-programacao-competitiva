// Problema G: contra a simulação do enunciado, com LCA calculado subindo
// pelos pais; depois, árvores grandes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

string entrada(const vector<int>& pai, const vector<long long>& v) {
    int n = pai.size() - 1;
    string e = to_string(n) + "\n";
    for (int i = 2; i <= n; i++) e += to_string(pai[i]) + " ";
    e += "\n";
    for (int i = 1; i <= n; i++) e += to_string(v[i]) + " ";
    return e + "\n";
}

int main() {
    mt19937 rng(1);
    // Árvore com rótulos embaralhados e raiz 1. O pai do k-ésimo vértice é
    // um dos "largura" anteriores: 1 dá um caminho.
    auto sorteia = [&](int n, int largura) {
        vector<int> rot(n), pai(n + 1);
        iota(rot.begin(), rot.end(), 1);
        shuffle(rot.begin() + 1, rot.end(), rng);
        for (int k = 1; k < n; k++)
            pai[rot[k]] = rot[k - 1 - rng() % min(k, largura)];
        return pai;
    };

    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 14 + 2;
        auto pai = sorteia(n, caso % 3 == 0 ? 1 : caso % 3 == 1 ? 3 : n);
        vector<long long> v(n + 1), u(n + 1);
        for (int i = 1; i <= n; i++) v[i] = rng() % (MOD - 1) + 1;

        auto acima = [&](int x) {  // x e seus ancestrais, de baixo para cima
            vector<int> c;
            for (; x; x = pai[x]) c.push_back(x);
            return c;
        };
        for (int i = 1; i <= n; i++) {
            vector<int> a;
            for (int x = 1; x <= n; x++) {
                auto c = acima(x);
                if (count(c.begin(), c.end(), i)) a.push_back(x);
            }
            long long pot = 1;
            for (size_t j = 0; j + 1 < a.size(); j++) {
                pot = pot * 2 % MOD;
                auto c = acima(a[j]), d = acima(a[j + 1]);
                int lca = *find_first_of(c.begin(), c.end(),
                                         d.begin(), d.end());
                u[lca] = (u[lca] + pot * v[i]) % MOD;
            }
        }
        string s;
        for (int i = 1; i <= n; i++) s += to_string(u[i]) + "\n";
        assert(roda(entrada(pai, v)) == s);
    }

    // Tamanho máximo. A soma dos u_i é a soma de v_i * (2^k - 2), em que k
    // é o tamanho da subárvore de i.
    int n = 200000;
    for (int largura : {1, 3, n}) {
        auto pai = sorteia(n, largura);
        vector<long long> v(n + 1);
        for (int i = 1; i <= n; i++) v[i] = rng() % (MOD - 1) + 1;
        vector<vector<int>> filhos(n + 1);
        for (int i = 2; i <= n; i++) filhos[pai[i]].push_back(i);
        vector<int> ordem{1}, tam(n + 1, 1);
        for (int i = 0; i < n; i++)
            for (int f : filhos[ordem[i]]) ordem.push_back(f);
        for (int i = n - 1; i > 0; i--) tam[pai[ordem[i]]] += tam[ordem[i]];
        vector<long long> pot(n + 1, 1);
        for (int i = 1; i <= n; i++) pot[i] = pot[i - 1] * 2 % MOD;
        long long esperado = 0, soma = 0, x;
        for (int i = 1; i <= n; i++)
            esperado = (esperado + v[i] * (pot[tam[i]] - 2 + MOD)) % MOD;
        istringstream saida(roda(entrada(pai, v)));
        while (saida >> x) soma = (soma + x) % MOD;
        assert(soma == esperado);
    }
}
