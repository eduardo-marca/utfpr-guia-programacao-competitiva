#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;
    while (cin >> a >> b && (a != 0 || b != 0)) {
        if (a < b) swap(a, b);
        bool stan = true;  // de quem é a vez
        // Enquanto b < a < 2b, só existe uma jogada: (a, b) -> (b, a - b).
        while (a % b != 0 && a / b < 2) {
            a -= b;
            swap(a, b);
            stan = !stan;
        }
        // Quem joga agora zera um número ou pode escolher: ele vence.
        cout << (stan ? "Stan" : "Ollie") << " wins\n";
    }
}
