#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string cima, baixo;
        cin >> n >> cima >> baixo;
        int sapos = count(cima.begin(), cima.end(), 'f') +
                    count(baixo.begin(), baixo.end(), 'f');
        cout << sapos % 2 << '\n';
    }
}
