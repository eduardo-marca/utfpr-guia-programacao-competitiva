#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;

    if (b >= 2 * a) {
        // A soma nunca chega a 2a, por mais fatias que ele coma.
        cout << -1 << '\n';
    } else {
        // As metades são exatas em double: são no máximo 7 fatias.
        double soma = 0, fatia = a;
        int k = 0;
        while (soma < b) {
            soma += fatia;
            fatia /= 2;
            k++;
        }
        cout << k << '\n';
    }
}
