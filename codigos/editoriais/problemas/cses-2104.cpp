#include <bits/stdc++.h>
using namespace std;

// Posições onde começam os sufixos de s, em ordem alfabética.
vector<int> ordenaSufixos(const string& s) {
    int n = s.size(), classes = 26;
    vector<int> sa(n), aux(n), classe(n), nova(n);
    for (int i = 0; i < n; i++) classe[i] = s[i] - 'a';
    iota(aux.begin(), aux.end(), 0);

    for (int tam = 0;;) {
        // aux já está na ordem da segunda metade. Ordena pela primeira,
        // por contagem, sem trocar a ordem dos empates.
        vector<int> cont(classes + 1, 0);
        for (int i = 0; i < n; i++) cont[classe[i] + 1]++;
        for (int c = 0; c < classes; c++) cont[c + 1] += cont[c];
        for (int i : aux) sa[cont[classe[i]]++] = i;

        // Sufixos iguais nas primeiras max(1, 2 * tam) letras ficam na
        // mesma classe.
        auto segunda = [&](int i) {
            return i + tam < n ? classe[i + tam] : -1;
        };
        classes = 0;
        for (int k = 0; k < n; k++) {
            int i = sa[k], j = k > 0 ? sa[k - 1] : -1;
            bool igual = k > 0 && classe[i] == classe[j] &&
                         segunda(i) == segunda(j);
            if (!igual) classes++;
            nova[i] = classes - 1;
        }
        swap(classe, nova);
        if (classes == n) return sa;

        // Próxima rodada: a ordem pela segunda metade sai de sa.
        tam = max(1, 2 * tam);
        int k = 0;
        for (int i = max(0, n - tam); i < n; i++) aux[k++] = i;
        for (int i : sa)
            if (i >= tam) aux[k++] = i - tam;
    }
}

// Faixa [l, r) da lista de sufixos que começam com p.
pair<int, int> faixa(const string& s, const vector<int>& sa, const string& p) {
    auto l = partition_point(sa.begin(), sa.end(), [&](int i) {
        return s.compare(i, p.size(), p) < 0;
    });
    auto r = partition_point(l, sa.end(), [&](int i) {
        return s.compare(i, p.size(), p) == 0;
    });
    return {l - sa.begin(), r - sa.begin()};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, p;
    int k;
    cin >> s >> k;
    vector<int> sa = ordenaSufixos(s);

    // menor[j][i]: menor posição entre os 2^j sufixos da lista a partir de i
    int n = s.size();
    vector<vector<int>> menor = {sa};
    for (int j = 1; (1 << j) <= n; j++) {
        menor.push_back(vector<int>(n - (1 << j) + 1));
        for (int i = 0; i + (1 << j) <= n; i++)
            menor[j][i] = min(menor[j - 1][i],
                              menor[j - 1][i + (1 << (j - 1))]);
    }

    while (k--) {
        cin >> p;
        auto [l, r] = faixa(s, sa, p);
        if (l == r) {
            cout << -1 << '\n';
            continue;
        }
        int j = __lg(r - l);
        cout << min(menor[j][l], menor[j][r - (1 << j)]) + 1 << '\n';
    }
}
