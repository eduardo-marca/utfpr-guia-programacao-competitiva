#include <bits/stdc++.h>
using namespace std;

int k;
long long primo[20];

// Quantos números de 1 a m não são múltiplos de nenhum dos primos
// i, i + 1, ..., k - 1.
long long livres(int i, long long m) {
    if (m == 0 || i == k) return m;
    // Tira os múltiplos de primo[i] que escapam dos primos seguintes.
    return livres(i + 1, m) - livres(i + 1, m / primo[i]);
}

int main() {
    long long n;
    cin >> n >> k;
    for (int i = 0; i < k; i++) cin >> primo[i];
    cout << n - livres(0, n) << '\n';
}
