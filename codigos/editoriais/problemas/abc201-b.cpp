#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<int, string>> montanhas(n);
    for (auto& [altura, nome] : montanhas) cin >> nome >> altura;
    // O par é comparado primeiro pela altura.
    sort(montanhas.begin(), montanhas.end());
    cout << montanhas[n - 2].second << '\n';
}
