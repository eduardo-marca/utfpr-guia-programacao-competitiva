#include <bits/stdc++.h>
using namespace std;

struct No {
    int filho[2] = {0, 0};  // [0]: errou a questão; [1]: acertou
    int qtd = 0;            // participantes que passam por este nó
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    string t;
    cin >> n >> m >> k >> t;
    vector<string> s(n);
    for (string& x : s) cin >> x;

    vector<No> trie(1);  // o nó 0 é a raiz

    // Soma delta em todos os nós do caminho do participante i.
    auto soma = [&](int i, int delta) {
        int v = 0;
        for (int j = 0; j < k; j++) {
            int acertou = s[i][j] == t[j];
            if (trie[v].filho[acertou] == 0) {
                trie[v].filho[acertou] = trie.size();
                trie.emplace_back();
            }
            v = trie[v].filho[acertou];
            trie[v].qtd += delta;
        }
    };

    // Segue o participante i até ele ser classificado ou eliminado.
    auto classificado = [&](int i) {
        int v = 0, vagas = m;
        for (int j = 0; j < k; j++) {
            // Os indefinidos são os que passam por v. Se ninguém acertou, o
            // filho não existe e vale 0: é a raiz, cuja qtd nunca muda.
            int certos = trie[trie[v].filho[1]].qtd;
            int acertou = s[i][j] == t[j];
            if (certos <= vagas) {  // quem acertou se classifica
                if (acertou) return true;
                vagas -= certos;
            } else {                // quem errou é eliminado
                if (!acertou) return false;
            }
            v = trie[v].filho[acertou];
        }
        return false;  // indefinido até o fim
    };

    for (int i = 0; i < n; i++) soma(i, 1);
    int q;
    cin >> q;
    while (q--) {
        int i, j;
        cin >> i >> j;
        i--, j--;
        soma(i, -1);
        s[i][j] = s[i][j] == 'o' ? 'x' : 'o';
        soma(i, 1);
        cout << (classificado(i) ? "Yes" : "No") << '\n';
    }
}
