#include <bits/stdc++.h>
using namespace std;

int main() {
    string msg, crib;
    cin >> msg >> crib;
    int n = msg.size(), m = crib.size();
    int total = 0;
    for (int ini = 0; ini + m <= n; ini++) {
        bool possivel = true;
        for (int j = 0; j < m && possivel; j++)
            if (msg[ini + j] == crib[j]) possivel = false;
        if (possivel) total++;
    }
    cout << total << '\n';
}
