#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n), vezes(101, 0);  // vezes[x]: quantos lances de valor x
    for (int& x : a) {
        cin >> x;
        vezes[x]++;
    }

    int vencedor = -1;  // índice a partir de 0, ou -1 se ainda não há
    for (int i = 0; i < n; i++) {
        if (vezes[a[i]] != 1) continue;  // alguém repetiu este lance
        if (vencedor == -1 || a[i] > a[vencedor]) vencedor = i;
    }
    cout << (vencedor == -1 ? -1 : vencedor + 1) << '\n';
}
