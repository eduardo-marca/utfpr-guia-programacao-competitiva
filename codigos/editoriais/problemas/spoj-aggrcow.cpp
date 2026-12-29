#include <bits/stdc++.h>
using namespace std;

// Dá para colocar c vacas com distância de pelo menos d entre vizinhas?
bool cabem(const vector<int>& x, int c, int d) {
    int colocadas = 1, ultima = x[0];
    for (int pos : x) {
        if (pos - ultima >= d) {
            colocadas++;
            ultima = pos;
        }
    }
    return colocadas >= c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, c;
        cin >> n >> c;
        vector<int> x(n);
        for (int& pos : x) cin >> pos;
        sort(x.begin(), x.end());

        int bom = 0;                       // distância 0 sempre serve
        int ruim = x.back() - x[0] + 1;    // esta nunca serve
        while (ruim - bom > 1) {
            int meio = bom + (ruim - bom) / 2;
            if (cabem(x, c, meio)) bom = meio;
            else ruim = meio;
        }
        cout << bom << '\n';
    }
}
