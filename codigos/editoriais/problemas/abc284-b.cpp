#include <bits/stdc++.h>
using namespace std;

void resolve() {
    int n;
    cin >> n;
    int impares = 0;  // começa do zero em cada caso
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        if (a % 2 == 1) impares++;
    }
    cout << impares << '\n';
}

int main() {
    int t;
    cin >> t;
    while (t--) resolve();
}
