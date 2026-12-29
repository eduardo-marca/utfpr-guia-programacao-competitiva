#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int x = 0;
        bool grande = false;  // existe pilha com 2 ou mais pedras?
        for (int i = 0; i < n; i++) {
            int s;
            cin >> s;
            x ^= s;
            if (s > 1) grande = true;
        }
        // Só pilhas de 1: x == 0 quer dizer quantidade par de pilhas.
        bool primeiro = grande ? x != 0 : x == 0;
        cout << (primeiro ? "First" : "Second") << '\n';
    }
}
