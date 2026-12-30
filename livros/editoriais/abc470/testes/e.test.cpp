// Problema E: todos os N <= 5 e L <= 5, com valores aleatórios, contra uma
// busca que experimenta todas as jogadas possíveis em cada situação,
// inclusive abrir cartas já conhecidas e escolher pelo valor.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

struct Forca {
    vector<int> a;
    map<pair<vector<int>, int>, double> memo;

    // est[i]: 0, 1 ou 2 cartas conhecidas do valor i; 3 se já saiu.
    static int ocultas(const vector<int>& est) {
        int t = 0;
        for (int e : est) t += e == 3 ? 0 : 2 - e;
        return t;
    }

    // A carta i está aberta (e já contada em est). Melhor segunda carta.
    double segunda(const vector<int>& est, int i, int vidas) {
        double melhor = 0;
        vector<int> sem_i = est;
        sem_i[i] = 3;
        if (est[i] == 2) melhor = a[i] + valor(sem_i, vidas);
        for (size_t j = 0; j < est.size(); j++)  // outra carta conhecida
            if ((int)j != i && (est[j] == 1 || est[j] == 2))
                melhor = max(melhor, valor(est, vidas - 1));
        int t = ocultas(est);
        if (t > 0) {
            double soma = 0;
            for (size_t j = 0; j < est.size(); j++) {
                if (est[j] >= 2) continue;
                double p = (2.0 - est[j]) / t;
                if ((int)j == i) {
                    soma += p * (a[i] + valor(sem_i, vidas));
                } else {
                    vector<int> novo = est;
                    novo[j]++;
                    soma += p * valor(novo, vidas - 1);
                }
            }
            melhor = max(melhor, soma);
        }
        return melhor;
    }

    double valor(const vector<int>& est, int vidas) {
        if (vidas == 0) return 0;
        auto chave = make_pair(est, vidas);
        auto it = memo.find(chave);
        if (it != memo.end()) return it->second;
        double melhor = 0;
        for (size_t i = 0; i < est.size(); i++)  // primeira já conhecida
            if (est[i] == 1 || est[i] == 2)
                melhor = max(melhor, segunda(est, i, vidas));
        int t = ocultas(est);
        if (t > 0) {
            double soma = 0;
            for (size_t i = 0; i < est.size(); i++) {
                if (est[i] >= 2) continue;
                vector<int> novo = est;
                novo[i]++;
                soma += (2.0 - est[i]) / t * segunda(novo, i, vidas);
            }
            melhor = max(melhor, soma);
        }
        return memo[chave] = melhor;
    }
};

int main() {
    mt19937 rng(1);
    for (int n = 1; n <= 5; n++)
        for (int vidas = 1; vidas <= 5; vidas++)
            for (int caso = 0; caso < 4; caso++) {
                set<int> s;
                int maximo = caso % 2 ? 100000 : 8;
                while ((int)s.size() < n) s.insert(rng() % maximo + 1);
                Forca forca{vector<int>(s.begin(), s.end()), {}};
                string ent = to_string(n) + " " + to_string(vidas) + "\n";
                for (int x : s) ent += to_string(x) + " ";
                double esperado = forca.valor(vector<int>(n, 0), vidas);
                double obtido = stod(roda(ent + "\n"));
                assert(abs(obtido - esperado) <= 1e-9 * max(1.0, esperado));
            }

    // Com N = L = 200, as vidas sempre bastam: cada erro começa com a
    // primeira carta de um par novo, e o primeiro erro mostra dois pares
    // novos. São no máximo N - 1 erros, e a resposta é a soma de tudo.
    string ent = "200 200\n";
    for (int i = 1; i <= 200; i++) ent += to_string(i) + " ";
    assert(abs(stod(roda(ent + "\n")) - 20100) < 1e-6);
}
