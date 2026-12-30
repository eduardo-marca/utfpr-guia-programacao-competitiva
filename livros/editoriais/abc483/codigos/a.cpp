#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    // Cada folha leva duas páginas; se n é ímpar, a última leva só uma.
    cout << (n + 1) / 2 << '\n';
}
