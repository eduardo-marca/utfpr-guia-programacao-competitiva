#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, y;
    cin >> n >> y;
    y /= 1000;  // daqui em diante, tudo em milhares
    for (int a = 0; a <= n; a++) {          // notas de 10000
        for (int b = 0; a + b <= n; b++) {  // notas de 5000
            int c = n - a - b;              // o resto é de 1000
            if (10 * a + 5 * b + c == y) {
                cout << a << ' ' << b << ' ' << c << '\n';
                return 0;
            }
        }
    }
    cout << "-1 -1 -1\n";
}
