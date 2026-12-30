#include <bits/stdc++.h>
using namespace std;

int main() {
    int k;
    cin >> k;
    vector<int> a(k);
    for (int& v : a) cin >> v;

    // Com a bola 9 na mesa, o alvo é a menor; sem ela, o jogo acabou.
    bool tem_nove = count(a.begin(), a.end(), 9) > 0;
    cout << (tem_nove ? *min_element(a.begin(), a.end()) : -1) << '\n';
}
