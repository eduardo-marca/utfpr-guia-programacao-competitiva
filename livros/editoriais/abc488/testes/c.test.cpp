// Problema C: todas as cadeias de até 9 caracteres, contra uma BFS que
// faz as trocas de verdade.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

bool bloco(const string& s) {
    int l = s.find('1'), r = s.rfind('1');
    return count(s.begin(), s.end(), '1') == r - l + 1;
}

int bfs(const string& ini) {
    map<string, int> dist{{ini, 0}};
    queue<string> fila;
    fila.push(ini);
    while (true) {
        string s = fila.front();
        fila.pop();
        if (bloco(s)) return dist[s];
        int d = dist[s];
        for (size_t i = 0; i < s.size(); i++)
            for (size_t j = i + 1; j < s.size(); j++) {
                string t = s;
                swap(t[i], t[j]);
                if (dist.emplace(t, d + 1).second) fila.push(t);
            }
    }
}

int main() {
    for (int n = 2; n <= 9; n++)
        for (int m = 1; m < 1 << n; m++) {
            string s(n, '0');
            for (int i = 0; i < n; i++)
                if (m >> i & 1) s[i] = '1';
            string e = to_string(n) + "\n" + s + "\n";
            assert(roda(e) == to_string(bfs(s)) + "\n");
        }
}
