#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n + 1), pos(n);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            pos[a[i]] = i;
        }

        // O k-ésimo maior valor de f é o MEX do prefixo de tamanho p.
        int p = n - k + 1;

        // mex: menor valor que está fora do prefixo.
        int mex = 0;
        while (mex < n && pos[mex] <= p) mex++;

        if (mex == p) {  // o prefixo já é 0, 1, ..., p-1 em alguma ordem
            cout << -1 << '\n';
            continue;
        }
        // Traz o valor que falta e manda embora o maior do prefixo.
        int maior = max_element(a.begin() + 1, a.begin() + p + 1) - a.begin();
        cout << maior << ' ' << pos[mex] << '\n';
    }
}
