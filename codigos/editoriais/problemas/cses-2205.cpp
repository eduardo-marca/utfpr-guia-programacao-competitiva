#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> codigo = {""};  // código de Gray de tamanho 0
    for (int tam = 1; tam <= n; tam++) {
        vector<string> novo;
        // A lista atual com 0 na frente e, depois, ela de trás para frente
        // com 1 na frente.
        for (int i = 0; i < (int)codigo.size(); i++)
            novo.push_back("0" + codigo[i]);
        for (int i = (int)codigo.size() - 1; i >= 0; i--)
            novo.push_back("1" + codigo[i]);
        codigo = novo;
    }
    for (const string& s : codigo) cout << s << '\n';
}
