#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    cin >> h >> w;
    for (int i = 0; i < h; i++) {
        string linha;
        for (int j = 0; j < w; j++) {
            int a;
            cin >> a;
            if (a == 0) linha += '.';
            else linha += char('A' + a - 1);  // 1 vira A, 2 vira B...
        }
        cout << linha << '\n';
    }
}
