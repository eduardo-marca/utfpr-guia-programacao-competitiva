#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2026 D (Divine Lights): só a quantidade de lâmpadas acesas importa.
// Todas trocam (x vira n - x) e a lâmpada i volta ao que era. O(N).
int main() {
    string s;
    cin >> s;
    int n = sz(s), x = count(all(s), '1');
    int menor = n, maior = 0;
    for (int i = 0; i < n; i++) {
        // Antes do dia i (a partir de 0), a lâmpada i já trocou i vezes.
        int acesa = (s[i] - '0') ^ (i & 1);
        x = n - x + (acesa ? 1 : -1);
        menor = min(menor, x), maior = max(maior, x);
    }
    cout << menor << " " << maior << "\n";
}
