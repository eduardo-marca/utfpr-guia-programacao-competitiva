#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;

    // Em centésimos de centímetro: 1 polegada = 254 e 1 cm = 100.
    // Assim a comparação é toda feita com inteiros.
    cout << (254 * a > 100 * b ? "A" : "B") << '\n';
}
