#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    string t = s + '#' + string(s.rbegin(), s.rend());

    // Função Z: z[i] = maior prefixo de t que também começa em i
    int tam = t.size();
    vector<int> z(tam, 0);
    for (int i = 1, l = 0, r = 0; i < tam; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < tam && t[z[i]] == t[i + z[i]]) z[i]++;
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    vector<int> grau(n + 1, 0);
    ll soma = 0;
    for (int i = 1; i <= n; i++) {
        // os i últimos caracteres de t são o prefixo de tamanho i invertido
        bool palindromo = z[tam - i] == i;
        if (palindromo) grau[i] = grau[i / 2] + 1;
        soma += grau[i];
    }
    cout << soma << '\n';
}
