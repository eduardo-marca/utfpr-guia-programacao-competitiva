#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MOD = 1'000'000'007;
    string s;
    int k;
    cin >> s >> k;

    // Trie: filho[v][c] é o nó aonde se chega de v com a letra c (0 = não há).
    vector<array<int, 26>> filho(1);
    vector<bool> palavra(1, false);
    while (k--) {
        string p;
        cin >> p;
        int v = 0;
        for (char c : p) {
            if (filho[v][c - 'a'] == 0) {
                filho[v][c - 'a'] = filho.size();
                filho.push_back({});
                palavra.push_back(false);
            }
            v = filho[v][c - 'a'];
        }
        palavra[v] = true;
    }

    // jeitos[i]: maneiras de montar o fim da frase, a partir da posição i
    int n = s.size();
    vector<int> jeitos(n + 1, 0);
    jeitos[n] = 1;
    for (int i = n - 1; i >= 0; i--) {
        int v = 0;
        for (int j = i; j < n; j++) {
            v = filho[v][s[j] - 'a'];
            if (v == 0) break;  // nenhuma palavra começa assim
            if (palavra[v]) jeitos[i] = (jeitos[i] + jeitos[j + 1]) % MOD;
        }
    }
    cout << jeitos[0] << '\n';
}
