#include <bits/stdc++.h>
using namespace std;

int n;
long long p[20];

// Menor diferença possível se as maçãs 0..i-1 já foram divididas
// e a diferença entre os dois grupos é dif.
long long divide(int i, long long dif) {
    if (i == n) return abs(dif);
    return min(divide(i + 1, dif + p[i]),   // maçã i no primeiro grupo
               divide(i + 1, dif - p[i]));  // maçã i no segundo grupo
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> p[i];
    cout << divide(0, 0) << '\n';
}
