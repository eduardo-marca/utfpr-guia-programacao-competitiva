#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    // Cartas iguais: forma a trinca. Diferentes: forma o maior par possível.
    cout << max(a, b) << '\n';
}
