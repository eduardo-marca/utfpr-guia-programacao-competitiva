// Problema B: contra a definição ao pé da letra, trocando cada letra do voto
// por todas as outras e procurando o resultado entre os nomes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        const int letras = 2 + rng() % 2, tam = 1 + rng() % 3;
        auto palavra = [&] {
            string s(1 + rng() % tam, 'a');
            for (char& c : s) c += rng() % letras;
            return s;
        };
        map<string, int> id;
        vector<string> nomes;
        for (int i = 1 + rng() % 6; i > 0; i--) {
            string s = palavra();
            if (id.emplace(s, nomes.size()).second) nomes.push_back(s);
        }
        const int m = 1 + rng() % 8;
        vector<int> votos(nomes.size(), 0);
        string e = to_string(nomes.size()) + " " + to_string(m) + "\n";
        for (auto& s : nomes) e += s + "\n";
        for (int j = 0; j < m; j++) {
            string t = palavra();
            e += t + "\n";
            if (id.count(t)) {
                votos[id[t]]++;
                continue;
            }
            set<int> achados;
            for (size_t p = 0; p < t.size(); p++)
                for (char c = 'a'; c <= 'z'; c++) {
                    string u = t;
                    u[p] = c;
                    if (id.count(u)) achados.insert(id[u]);
                }
            if (achados.size() == 1) votos[*achados.begin()]++;
        }
        string esperado;
        for (int v : votos) esperado += to_string(v) + "\n";
        assert(roda(e) == esperado);
    }
}
