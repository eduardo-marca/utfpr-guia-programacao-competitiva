#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    priority_queue<long long> precos;  // o maior fica no topo
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        precos.push(a);
    }
    while (m--) {  // cada cupom vai para o item mais caro do momento
        long long maior = precos.top();
        precos.pop();
        precos.push(maior / 2);
    }
    long long total = 0;
    while (!precos.empty()) {
        total += precos.top();
        precos.pop();
    }
    cout << total << '\n';
}
