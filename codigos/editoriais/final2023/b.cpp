#include <bits/stdc++.h>
using namespace std;

// Final 2023 B (Blackboard Game): o segundo jogador só vence se cada valor
// aparece uma quantidade de vezes múltipla de 3. O(N log N).
int main() {
    int n;
    cin >> n;
    map<int, int> cont;
    for (int i = 0; i < 3 * n; i++) {
        int x;
        cin >> x;
        cont[x]++;
    }
    bool vence = false;
    for (auto [x, c] : cont) vence |= c % 3 != 0;
    cout << (vence ? "Y" : "N") << "\n";
}
