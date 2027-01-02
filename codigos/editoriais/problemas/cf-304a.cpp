#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int total = 0;
    for (int a = 1; a <= n; a++) {
        for (int b = a; a * a + b * b <= n * n; b++) {
            int soma = a * a + b * b;
            int c = round(sqrt(soma));
            if (c * c == soma) total++;  // a soma é um quadrado perfeito
        }
    }
    cout << total << '\n';
}
