#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, carlos;
    cin >> n >> carlos;  // o primeiro candidato é sempre o Carlos
    bool eleito = true;
    for (int i = 1; i < n; i++) {
        int votos;
        cin >> votos;
        if (votos > carlos) eleito = false;  // empate não tira a vitória dele
    }
    cout << (eleito ? 'S' : 'N') << '\n';
}
