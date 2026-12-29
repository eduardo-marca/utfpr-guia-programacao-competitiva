#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x = 0;
    cin >> n;
    while (n--) {
        string comando;
        cin >> comando;
        if (comando[1] == '+') x++;  // o caractere do meio é sempre o sinal
        else x--;
    }
    cout << x << '\n';
}
