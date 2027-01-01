#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, inteira, centesimos;
    char ponto;
    cin >> a >> inteira >> ponto >> centesimos;  // 1.10 vira 1 . 10
    long long b = 100 * inteira + centesimos;    // 110
    cout << a * b / 100 << '\n';
}
