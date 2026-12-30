#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<string> s(n);
    for (string& linha : s) cin >> linha;

    // Torneira entupida: a linha dela não tem nenhum 'o'.
    for (int i = 0; i < n; i++) {
        bool tem_agua = false;
        for (int j = 0; j < m; j++)
            if (s[i][j] == 'o') tem_agua = true;
        if (!tem_agua) cout << "Faucet " << i + 1 << '\n';
    }

    // Ralo entupido: a coluna dele não tem nenhum 'o'.
    for (int j = 0; j < m; j++) {
        bool tem_agua = false;
        for (int i = 0; i < n; i++)
            if (s[i][j] == 'o') tem_agua = true;
        if (!tem_agua) cout << "Drain " << j + 1 << '\n';
    }
}
