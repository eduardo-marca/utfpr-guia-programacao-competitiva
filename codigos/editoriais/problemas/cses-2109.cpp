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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long k;
    cin >> s >> k;
    int n = s.size();
    vector<int> sa = ordenaSufixos(s);
    // soma[i]: total de letras dos i primeiros sufixos da lista
    vector<long long> soma(n + 1, 0);
    for (int i = 0; i < n; i++) soma[i + 1] = soma[i] + n - sa[i];

    int l = 0, r = n;  // sufixos que começam com a resposta parcial
    string resposta;
    while (true) {
        int d = resposta.size();
        // O sufixo que acabou na resposta parcial, se existir, é o primeiro.
        if (sa[l] + d == n) l++;
        // Escolhe a próxima letra.
        while (true) {
            char c = s[sa[l] + d];
            int m = partition_point(sa.begin() + l, sa.begin() + r, [&](int i) {
                        return s[i + d] == c;
                    }) - sa.begin();
            // Trechos com mais de d letras que começam com resposta + c
            long long trechos = soma[m] - soma[l] - (long long)(m - l) * d;
            if (k <= trechos) {
                resposta += c;
                r = m;
                break;
            }
            k -= trechos;
            l = m;
        }
        if (k <= r - l) break;  // é uma das cópias da própria resposta
        k -= r - l;
    }
    cout << resposta << '\n';
}
