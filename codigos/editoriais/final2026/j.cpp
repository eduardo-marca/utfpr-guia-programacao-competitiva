#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Final 2026 J (Just Four Pieces): se R != C, o corte (1, 1) serve; se
// R = C >= 5, serve (1, 2). Lados iguais a 2 e quadrados até 4 não têm
// solução. O(1).
int main() {
    ll r, c;
    cin >> r >> c;
    if (min(r, c) == 2 || (r == c && r <= 4)) cout << "*\n";
    else if (r != c) cout << "1 1\n";
    else cout << "1 2\n";
}
