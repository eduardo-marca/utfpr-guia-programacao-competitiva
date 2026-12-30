#include <bits/stdc++.h>
using namespace std;

// SBC 2026 C (Câmbio): o menor entre o preço no Brasil e o convertido.
int main() {
    int t, c, k;
    cin >> t >> c >> k;
    cout << min(c, k * t) << '\n';
}
