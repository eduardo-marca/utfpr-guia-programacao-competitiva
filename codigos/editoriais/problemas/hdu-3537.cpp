#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (cin >> n) {
        set<int> caras;  // o conjunto descarta as posições repetidas
        for (int i = 0; i < n; i++) {
            int a;
            cin >> a;
            caras.insert(a);
        }
        int x = 0;
        for (int a : caras) {
            int g = 2 * a;
            // O valor precisa ter uma quantidade ímpar de bits 1.
            if (__builtin_popcount(g) % 2 == 0) g++;
            x ^= g;
        }
        cout << (x == 0 ? "Yes" : "No") << '\n';  // Yes: quem começa perde
    }
}
