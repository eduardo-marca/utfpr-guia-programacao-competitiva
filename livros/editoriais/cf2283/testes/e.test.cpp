// Problema E: gera todas as partições válidas de todas as strings com até 9
// caracteres.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

pair<int, int> forca(const string& s) {
    int n = s.size(), melhor = 0, modos = 0;
    vector<vector<int>> conj;
    function<void(int)> tenta = [&](int i) {
        if (i == n) {
            int custo = 0;
            for (auto& c : conj) {
                set<char> letras;
                for (int x : c) letras.insert(s[x]);
                custo += c.size() * letras.size();
            }
            if (custo > melhor) melhor = custo, modos = 0;
            modos += custo == melhor;
            return;
        }
        for (int j = 0; j < (int)conj.size(); j++) {
            bool ok = true;
            for (int x : conj[j]) ok &= s[x] == s[i] || i - x == 1;
            if (!ok) continue;
            conj[j].push_back(i);
            tenta(i + 1);
            conj[j].pop_back();
        }
        conj.push_back({i});
        tenta(i + 1);
        conj.pop_back();
    };
    tenta(0);
    return {melhor, modos};
}

int main() {
    string e, certo;
    int casos = 0;
    for (int n = 1; n <= 9; n++)
        for (int m = 0; m < 1 << n; m++, casos++) {
            string s;
            for (int i = 0; i < n; i++) s += "01"[m >> i & 1];
            auto [custo, modos] = forca(s);
            e += to_string(n) + "\n" + s + "\n";
            certo += to_string(custo) + " " + to_string(modos) + "\n";
        }
    assert(roda(to_string(casos) + "\n" + e) == certo);
}
