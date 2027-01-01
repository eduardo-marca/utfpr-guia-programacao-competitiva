#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    // A sequência é: ordenados (em ordem crescente) e depois novos.
    priority_queue<int, vector<int>, greater<int>> ordenados;
    queue<int> novos;
    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int x;
            cin >> x;
            novos.push(x);
        } else if (tipo == 2) {
            if (!ordenados.empty()) {
                cout << ordenados.top() << '\n';
                ordenados.pop();
            } else {
                cout << novos.front() << '\n';
                novos.pop();
            }
        } else {
            while (!novos.empty()) {
                ordenados.push(novos.front());
                novos.pop();
            }
        }
    }
}
