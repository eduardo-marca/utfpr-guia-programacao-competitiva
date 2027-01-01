#include <bits/stdc++.h>
using namespace std;

bitset<3000> g[3000];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < n; j++) g[i][j] = s[j] == '1';
    }
    long long total = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (g[i][j]) total += (g[i] & g[j]).count();  // vizinhos em comum
        }
    }
    cout << total / 3 << '\n';  // cada triângulo foi contado por 3 arestas
}
