#include <bits/stdc++.h>
using namespace std;

int main() {
    char c;
    cin >> c;
    const string ciclo = "BYR";
    // A próxima cor é a posição seguinte; depois da última, volta a 0.
    cout << ciclo[(ciclo.find(c) + 1) % 3] << '\n';
}
