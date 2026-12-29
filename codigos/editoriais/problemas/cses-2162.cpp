#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    queue<int> roda;
    for (int i = 1; i <= n; i++) roda.push(i);
    while (!roda.empty()) {
        roda.push(roda.front());  // o primeiro é pulado: vai para o fim
        roda.pop();
        cout << roda.front() << ' ';  // o seguinte sai
        roda.pop();
    }
    cout << '\n';
}
