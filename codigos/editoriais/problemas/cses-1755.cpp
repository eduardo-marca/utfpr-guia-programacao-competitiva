#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    vector<int> qtd(26, 0);
    for (char c : s) qtd[c - 'A']++;

    string metade, meio;
    int impares = 0;
    for (int i = 0; i < 26; i++) {
        metade += string(qtd[i] / 2, 'A' + i);
        if (qtd[i] % 2 == 1) {
            impares++;
            meio = string(1, 'A' + i);  // a letra que sobra vai ao centro
        }
    }
    if (impares > 1) {
        cout << "NO SOLUTION\n";
        return 0;
    }
    string volta(metade.rbegin(), metade.rend());
    cout << metade << meio << volta << '\n';
}
