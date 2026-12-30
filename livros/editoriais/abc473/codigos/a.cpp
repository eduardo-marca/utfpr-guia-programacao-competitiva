#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int soma = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        if (i > n / 2) soma += a;  // só a segunda metade conta
    }
    cout << soma << '\n';
}
