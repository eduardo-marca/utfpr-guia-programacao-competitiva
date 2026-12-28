#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    string s;
    cin >> n >> k >> s;

    // Conta os começos de bloco: lâmpadas acesas cuja vizinha k posições
    // à esquerda não existe ou está apagada.
    int blocos = 0;
    for (int i = 0; i < n; i++)
        if (s[i] == 'o' && (i < k || s[i - k] == '.')) blocos++;
    cout << blocos << '\n';
}
