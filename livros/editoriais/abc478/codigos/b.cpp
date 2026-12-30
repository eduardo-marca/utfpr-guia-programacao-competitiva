#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, v;
    cin >> n >> v;
    vector<int> w(n + 1);  // índices a partir de 1: o índice é o preço
    for (int i = 1; i <= n; i++) cin >> w[i];

    int melhor = 0;
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            for (int k = j + 1; k <= n && i + j + k <= v; k++)
                melhor = max(melhor, w[i] + w[j] + w[k]);
    cout << melhor << '\n';
}
