#include <bits/stdc++.h>
using namespace std;

// Resumo de um trecho, com A valendo +1 e B valendo -1.
struct No {
    int soma = 0;
    int menor = 0;  // menor soma de prefixo, contando o prefixo vazio
};

No junta(const No& esq, const No& dir) {
    return {esq.soma + dir.soma, min(esq.menor, esq.soma + dir.menor)};
}

No folha(char c) {
    if (c == 'A') return {1, 0};
    return {-1, -1};
}

struct SegTree {
    int n = 1;
    vector<No> t;

    SegTree(const string& s) {
        while (n < (int)s.size()) n *= 2;
        t.resize(2 * n);  // as folhas que sobram ficam neutras
        for (size_t i = 0; i < s.size(); i++) t[n + i] = folha(s[i]);
        for (int i = n - 1; i >= 1; i--) t[i] = junta(t[2 * i], t[2 * i + 1]);
    }
    void troca(int i, char c) {
        i += n;
        t[i] = folha(c);
        for (i /= 2; i >= 1; i /= 2) t[i] = junta(t[2 * i], t[2 * i + 1]);
    }
    // Resumo do trecho [l, r). A ordem importa: acumulamos separadamente
    // o que vem da esquerda e o que vem da direita.
    No consulta(int l, int r) const {
        No esq, dir;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) esq = junta(esq, t[l++]);
            if (r & 1) dir = junta(t[--r], dir);
        }
        return junta(esq, dir);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> s >> q;
    SegTree seg(s);
    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int i;
            char c;
            cin >> i >> c;
            seg.troca(i - 1, c);
        } else {
            int l, r;
            cin >> l >> r;
            // Todo prefixo precisa ter pelo menos tantos A quanto B.
            bool ok = seg.consulta(l - 1, r).menor >= 0;
            cout << (ok ? "Yes" : "No") << '\n';
        }
    }
}
