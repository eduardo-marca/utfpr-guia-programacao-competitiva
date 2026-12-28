#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> qtd(n + 1, 0);  // qtd[c]: quantas bolas têm a cor c
    for (int i = 0; i < n; i++) {
        int c;
        cin >> c;
        qtd[c]++;
    }
    // Ficam como estão as bolas da cor mais comum; as outras mudam.
    cout << n - *max_element(qtd.begin(), qtd.end()) << '\n';
}
