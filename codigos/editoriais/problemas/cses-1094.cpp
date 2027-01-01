#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long passos = 0, anterior = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        if (x < anterior) passos += anterior - x;  // sobe até o anterior
        else anterior = x;
    }
    cout << passos << '\n';
}
