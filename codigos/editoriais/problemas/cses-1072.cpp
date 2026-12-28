#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    for (long long k = 1; k <= n; k++) {
        long long casas = k * k;
        long long pares = casas * (casas - 1) / 2;
        long long ataques = 4 * (k - 1) * (k - 2);  // 2 por retângulo 2x3 ou 3x2
        cout << pares - ataques << '\n';
    }
}
