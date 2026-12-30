#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    // Mesmo lado da casa (coordenada 0) é o mesmo que mesmo sinal.
    bool mesmo_lado = (a > 0) == (b > 0);
    cout << (mesmo_lado ? "Yes" : "No") << '\n';
}
