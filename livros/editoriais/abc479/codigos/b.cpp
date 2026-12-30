#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;
    int seguidos = 0;  // dias de chuva seguidos que terminam no dia atual
    int melhor = 0;
    for (char c : s) {
        if (c == 'R') seguidos++;
        else seguidos = 0;
        melhor = max(melhor, seguidos);
    }
    cout << melhor << '\n';
}
