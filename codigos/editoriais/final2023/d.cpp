#include <bits/stdc++.h>
using namespace std;

// Final 2023 D (Deciphering WordWhiz): calcula a resposta do jogo para cada
// palavra do dicionário e compara com as registradas. O(N G).
int main() {
    int n, g;
    cin >> n;
    vector<string> p(n);
    for (auto& s : p) cin >> s;
    map<string, int> cont;
    for (auto& s : p) {
        string r;
        for (int i = 0; i < 5; i++) {
            if (s[i] == p[0][i]) r += '*';
            else r += p[0].find(s[i]) != string::npos ? '!' : 'X';
        }
        cont[r]++;
    }
    cin >> g;
    while (g--) {
        string r;
        cin >> r;
        cout << cont[r] << "\n";
    }
}
