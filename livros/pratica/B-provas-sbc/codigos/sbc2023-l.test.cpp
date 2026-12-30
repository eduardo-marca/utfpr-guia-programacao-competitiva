// Contra uma BFS em todas as strings alcançáveis.
#include "scripts/teste_solucao.hpp"
#include "sbc2023-l.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62821);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(2, 6), k = al(1, n - 1);
        string s;
        for (int i = 0; i < n; i++) s += char('a' + al(0, 3));
        set<string> v = {s};
        vector<string> fila = {s};
        for (int i = 0; i < sz(fila); i++)
            for (int j = 0; j + k < n; j++) {
                string t = fila[i];
                swap(t[j], t[j + k]);
                if (v.insert(t).second) fila.push_back(t);
            }
        assert(roda(s + "\n" + to_string(k)) == *v.begin() + "\n");
    }
}
