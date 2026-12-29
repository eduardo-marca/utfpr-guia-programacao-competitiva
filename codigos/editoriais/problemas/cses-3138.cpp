#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    // Um # entre as letras deixa todo palíndromo com um centro
    string t = "#";
    for (char c : s) t += string(1, c) + "#";
    int m = t.size();

    vector<int> raio(m, 0);  // raio em t = tamanho do palíndromo em s
    for (int i = 0, c = 0; i < m; i++) {
        int fim = c + raio[c];
        if (i < fim) raio[i] = min(fim - i, raio[2 * c - i]);
        while (i - raio[i] - 1 >= 0 && i + raio[i] + 1 < m &&
               t[i - raio[i] - 1] == t[i + raio[i] + 1])
            raio[i]++;
        if (i + raio[i] > fim) c = i;
    }

    // O centro mais à esquerda que alcança o fim dá o maior palíndromo
    int c = 0;
    for (int i = 0; i < n; i++) {
        int p = 2 * i + 1;  // posição de s[i] em t
        while (c + raio[c] < p) c++;
        cout << p - c + 1 << ' ';
    }
    cout << '\n';
}
