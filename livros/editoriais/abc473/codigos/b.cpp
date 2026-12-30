#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> qtd(101, 0);  // qtd[v]: quantas cartas têm o valor v
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        qtd[a]++;
    }
    int soma = 0;
    for (int v = 1; v <= 100; v++)
        if (qtd[v] % 2 == 1) soma += v;  // sobra exatamente uma carta
    cout << soma << '\n';
}
