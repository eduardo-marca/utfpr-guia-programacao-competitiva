#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    // Todos recebem m / n; as m % n uvas que sobram vão para os primeiros.
    for (int i = 1; i <= n; i++) cout << m / n + (i <= m % n) << '\n';
}
