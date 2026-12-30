#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> l(n);
    for (int& x : l) cin >> x;

    int total = accumulate(l.begin(), l.end(), 0);
    int esquerda = 0, melhor = total;
    // Quebra depois da parte i. A última parte fica sempre à direita.
    for (int i = 0; i + 1 < n; i++) {
        esquerda += l[i];
        int direita = total - esquerda;
        melhor = min(melhor, abs(esquerda - direita));
    }
    cout << melhor << '\n';
}
