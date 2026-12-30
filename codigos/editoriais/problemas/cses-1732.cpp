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

    string s;
    cin >> s;
    vector<int> borda = bordas(s);

    // A maior borda, depois a maior borda dela, e assim por diante.
    vector<int> tamanhos;
    for (int k = borda.back(); k > 0; k = borda[k - 1]) tamanhos.push_back(k);
    reverse(tamanhos.begin(), tamanhos.end());
    for (int k : tamanhos) cout << k << ' ';
    cout << '\n';
}
