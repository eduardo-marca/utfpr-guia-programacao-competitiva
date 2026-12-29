#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // fim[k]: menor último valor de uma subsequência crescente
    // com k + 1 elementos. O vetor fica sempre em ordem crescente.
    vector<int> fim;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        auto it = lower_bound(fim.begin(), fim.end(), x);
        if (it == fim.end()) fim.push_back(x);  // aumenta a maior de todas
        else *it = x;  // mesmo tamanho, com um final menor (ou igual)
    }
    cout << fim.size() << '\n';
}
