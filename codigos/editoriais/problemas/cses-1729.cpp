#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> p(k);
    for (int& v : p) cin >> v;

    // ganha[s]: quem joga com s palitos na mesa vence?
    vector<char> ganha(n + 1, false);  // com 0 palitos, já perdeu
    for (int s = 1; s <= n; s++)
        for (int v : p)
            if (v <= s && !ganha[s - v]) {  // deixa o outro perdendo
                ganha[s] = true;
                break;
            }

    for (int s = 1; s <= n; s++) cout << (ganha[s] ? 'W' : 'L');
    cout << '\n';
}
