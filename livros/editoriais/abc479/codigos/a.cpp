#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int soma = 0;
    for (int i = 1; i <= n; i++) {  // índices a partir de 1, como no enunciado
        int a;
        cin >> a;
        if (i % 2 == 1) soma += a;
    }
    cout << soma << '\n';
}
