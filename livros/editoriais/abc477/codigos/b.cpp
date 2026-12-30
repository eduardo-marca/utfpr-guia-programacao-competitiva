#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, d;
    cin >> n >> d;
    vector<int> x(n);
    for (int& v : x) cin >> v;

    vector<int> afastadas;
    for (int i = 0; i < n; i++) {
        bool afastada = true;
        for (int j = 0; j < n; j++)
            if (j != i && abs(x[i] - x[j]) < d) afastada = false;
        if (afastada) afastadas.push_back(i + 1);
    }

    cout << afastadas.size() << '\n';
    for (size_t k = 0; k < afastadas.size(); k++)
        cout << (k ? " " : "") << afastadas[k];
    cout << '\n';  // com K = 0, a segunda linha fica vazia
}
