#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    for (int caso = 1; caso <= t; caso++) {
        int k;
        cin >> k;
        int x = 0;
        for (int i = 0; i < k; i++) {
            int cinza, branca;  // um par de peças vizinhas
            cin >> cinza >> branca;
            x ^= branca - cinza - 1;  // casas livres entre as duas
        }
        cout << "Case " << caso << ": " << (x != 0 ? "Alice" : "Bob") << '\n';
    }
}
