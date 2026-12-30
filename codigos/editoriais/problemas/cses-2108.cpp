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

// comum[k]: letras iguais no começo dos sufixos sa[k - 1] e sa[k].
vector<int> prefixosComuns(const string& s, const vector<int>& sa) {
    int n = s.size();
    vector<int> lugar(n), comum(n, 0);
    for (int k = 0; k < n; k++) lugar[sa[k]] = k;
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (lugar[i] == 0) {
            h = 0;
            continue;
        }
        int j = sa[lugar[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        comum[lugar[i]] = h;
        if (h > 0) h--;  // o próximo sufixo perde só uma letra
    }
    return comum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long k;
    cin >> s >> k;
    int n = s.size();
    vector<int> sa = ordenaSufixos(s);
    vector<int> comum = prefixosComuns(s, sa);
    for (int i = 0; i < n; i++) {
        // Trechos novos: começos de sa[i] com mais de comum[i] letras.
        int novos = n - sa[i] - comum[i];
        if (k <= novos) {
            cout << s.substr(sa[i], comum[i] + k) << '\n';
            break;
        }
        k -= novos;
    }
}
