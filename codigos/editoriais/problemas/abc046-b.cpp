#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    long long maneiras = k;  // a primeira bola usa qualquer cor
    for (int i = 1; i < n; i++) {
        maneiras *= k - 1;  // as outras: qualquer uma, menos a anterior
    }
    cout << maneiras << '\n';
}
