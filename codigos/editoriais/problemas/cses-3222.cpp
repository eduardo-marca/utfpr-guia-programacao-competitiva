#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> x(n);
    for (int& v : x) cin >> v;
    map<int, int> vezes;  // quantas cópias de cada valor há na janela
    for (int i = 0; i < n; i++) {
        vezes[x[i]]++;  // entra o da direita
        if (i >= k) {   // sai o que ficou para trás
            auto it = vezes.find(x[i - k]);
            if (--it->second == 0) vezes.erase(it);
        }
        if (i >= k - 1) cout << vezes.size() << ' ';
    }
    cout << '\n';
}
