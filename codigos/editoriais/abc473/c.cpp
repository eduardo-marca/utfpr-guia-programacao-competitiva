#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> alunos(k, 0);  // turmas vazias também ficam aqui, com 0
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        alunos[a - 1]++;
    }
    int maior = *max_element(alunos.begin(), alunos.end());
    int felizes = 0;
    for (int q : alunos)
        if (q + 1 >= maior) felizes++;  // q + 1: Takahashi entra na turma
    cout << felizes << '\n';
}
