#include <bits/stdc++.h>
using namespace std;

// SBC 2023 A (Altura Mínima): quantos brinquedos aceitam a altura h. O(n).
int main() {
    int n, h, r = 0;
    cin >> n >> h;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        r += h >= a;
    }
    cout << r << '\n';
}
