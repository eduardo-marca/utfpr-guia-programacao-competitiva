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
        vector<int> quantos(n + 1, 0);  // pessoas de cada peso
        for (int i = 0; i < n; i++) {
            int w;
            cin >> w;
            quantos[w]++;
        }
        int melhor = 0;
        for (int s = 2; s <= 2 * n; s++) {
            int equipes = 0;
            for (int w = max(1, s - n); 2 * w < s; w++)
                equipes += min(quantos[w], quantos[s - w]);
            if (s % 2 == 0) equipes += quantos[s / 2] / 2;
            melhor = max(melhor, equipes);
        }
        cout << melhor << '\n';
    }
}
