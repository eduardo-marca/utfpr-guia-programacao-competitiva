#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& c : a) cin >> c;
    for (int& c : b) cin >> c;

    int melhor = 0;
    for (int r = 0; r < n; r++) {  // r: número de giros
        int iguais = 0;
        for (int i = 0; i < n; i++) {
            // O broche da posição i vai para a posição i + r (circular).
            if (b[i] == a[(i + r) % n]) iguais++;
        }
        melhor = max(melhor, iguais);
    }
    cout << melhor << '\n';
}
