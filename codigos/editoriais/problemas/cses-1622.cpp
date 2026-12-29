#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    sort(s.begin(), s.end());  // começa pela menor em ordem alfabética

    vector<string> todas;
    do {
        todas.push_back(s);
    } while (next_permutation(s.begin(), s.end()));

    cout << todas.size() << '\n';
    for (const string& t : todas) cout << t << '\n';
}
