#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int maior = 0, visiveis = 0;
    for (int i = 0; i < n; i++) {
        int h;
        cin >> h;
        if (h > maior) {
            visiveis++;
            maior = h;
        }
    }
    cout << visiveis << '\n';
}
