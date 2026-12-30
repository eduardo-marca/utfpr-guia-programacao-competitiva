#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n);
    for (int& v : x) cin >> v;

    for (int k = 0; k < n; k++) {
        int esq = x[k] - x[0];      // distância até a ponta esquerda
        int dir = x[n - 1] - x[k];  // distância até a ponta direita
        int resp;
        if (k == 0 || k == n - 1) {
            resp = max(esq, dir) / 2;  // só há um lado
        } else {
            // Primeiro o vizinho da direita, ou primeiro o da esquerda.
            int a = max(dir, esq + x[k + 1] - x[k]);
            int b = max(esq, dir + x[k] - x[k - 1]);
            resp = min(a, b) / 2;
        }
        cout << resp << '\n';
    }
}
