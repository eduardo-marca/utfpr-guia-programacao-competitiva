#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        map<int, int> vistos;  // quantos índices já tiveram cada a_i - i
        long long pares = 0;
        for (int i = 1; i <= n; i++) {
            int a;
            cin >> a;
            int& iguais = vistos[a - i];
            pares += iguais;  // cada um forma par com o atual
            iguais++;
        }
        cout << pares << '\n';
    }
}
