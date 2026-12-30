// CSES 1731 (Word Combinations): maneiras de escrever s como
// concatenação de palavras do dicionário, mod 1e9+7. DP de trás para
// frente: f[i] = soma de f[i + |w|] sobre as palavras w que começam em
// i, achadas descendo na trie a partir de s[i]. O(n^2 + soma dos |w|).
// Cole aqui a trie da apostila (trie.cpp):
#include "capitulos/14-strings/codigos/trie.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll MOD = 1000000007;
    string s;
    int k;
    cin >> s >> k;
    Trie tr;
    for (int i = 0; i < k; i++) {
        string w;
        cin >> w;
        tr.insere(w);
    }
    int n = sz(s);
    vll f(n + 1, 0);
    f[n] = 1;                               // sufixo vazio: uma maneira
    for (int i = n - 1; i >= 0; i--) {
        int v = 0;
        for (int j = i; j < n; j++) {       // desce na trie com s[i..j]
            v = tr.nxt[v][s[j] - 'a'];
            if (v == -1) break;
            if (tr.fim[v]) f[i] = (f[i] + f[j + 1]) % MOD;
        }
    }
    cout << f[0] << '\n';
}
