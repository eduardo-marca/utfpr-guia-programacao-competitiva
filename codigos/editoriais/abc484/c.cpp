#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& v : a) cin >> v;
    for (int& v : b) cin >> v;

    bool ok = true;  // listas iguais: devolve um elemento ao próprio lugar
    if (a != b) {
        // [l, r]: da primeira à última posição em que as listas diferem.
        int l = 0, r = n - 1;
        while (a[l] == b[l]) l++;
        while (a[r] == b[r]) r--;

        // Tenta levar a[l] até a posição r ou a[r] até a posição l.
        vector<int> direita = a, esquerda = a;
        rotate(direita.begin() + l, direita.begin() + l + 1,
               direita.begin() + r + 1);
        rotate(esquerda.begin() + l, esquerda.begin() + r,
               esquerda.begin() + r + 1);
        ok = direita == b || esquerda == b;
    }
    cout << (ok ? "Yes" : "No") << '\n';
}
