#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> x(n);
    for (int& v : x) cin >> v;
    int total = accumulate(x.begin(), x.end(), 0);

    // da[s]: dá para formar a soma s com as moedas já vistas?
    vector<bool> da(total + 1, false);
    da[0] = true;
    for (int v : x)
        // De trás para a frente, para usar cada moeda só uma vez.
        for (int s = total; s >= v; s--)
            if (da[s - v]) da[s] = true;

    vector<int> somas;
    for (int s = 1; s <= total; s++)
        if (da[s]) somas.push_back(s);
    cout << somas.size() << '\n';
    for (int s : somas) cout << s << ' ';
    cout << '\n';
}
