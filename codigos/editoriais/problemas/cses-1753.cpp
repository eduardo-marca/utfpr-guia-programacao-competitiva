#include <bits/stdc++.h>
using namespace std;

// borda[i]: tamanho da maior borda de s[0..i] (começo que também é fim,
// sem contar o trecho inteiro).
vector<int> bordas(const string& s) {
    int n = s.size();
    vector<int> borda(n, 0);
    for (int i = 1; i < n; i++) {
        int k = borda[i - 1];
        while (k > 0 && s[k] != s[i]) k = borda[k - 1];  // tenta uma menor
        if (s[k] == s[i]) k++;
        borda[i] = k;
    }
    return borda;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string texto, padrao;
    cin >> texto >> padrao;
    vector<int> borda = bordas(padrao);

    int m = padrao.size();
    int k = 0;  // quantas letras do padrão estão casadas agora
    int ocorrencias = 0;
    for (char c : texto) {
        // Ou o padrão já casou inteiro, ou a próxima letra não serve.
        while (k > 0 && (k == m || padrao[k] != c)) k = borda[k - 1];
        if (padrao[k] == c) k++;
        if (k == m) ocorrencias++;
    }
    cout << ocorrencias << '\n';
}
