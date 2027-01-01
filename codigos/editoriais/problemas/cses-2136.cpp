#include <bits/stdc++.h>
using namespace std;

// Menor número de bits diferentes entre dois números da lista. O atributo
// faz __builtin_popcount virar uma só instrução do processador.
__attribute__((target("popcnt"))) int menorDistancia(const vector<int>& v) {
    int n = v.size(), menor = 30;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            menor = min(menor, __builtin_popcount(v[i] ^ v[j]));
    return menor;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> v(n);
    for (int& x : v) {
        string s;
        cin >> s;
        x = stoi(s, nullptr, 2);  // lê o texto como número em base 2
    }
    cout << menorDistancia(v) << '\n';
}
