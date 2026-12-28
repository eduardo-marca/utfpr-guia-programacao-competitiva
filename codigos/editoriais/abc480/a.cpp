#include <bits/stdc++.h>
using namespace std;

int main() {
    string cima, baixo;
    cin >> cima >> baixo;
    // Lendo a grade em sequência, as posições 0 e 3 formam uma diagonal, e
    // as posições 1 e 2, a outra. As duas somam 3.
    string s = cima + baixo;
    bool diagonal = s.find('A') + s.find('D') == 3;
    cout << (diagonal ? "No" : "Yes") << '\n';
}
