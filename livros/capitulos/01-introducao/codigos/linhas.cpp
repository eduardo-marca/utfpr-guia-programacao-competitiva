// Lê n e depois n linhas inteiras (com espaços); imprime cada linha
// com o número de palavras dela.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cin >> ws;  // descarta o '\n' que sobrou depois do número
    for (int i = 0; i < n; i++) {
        string linha;
        getline(cin, linha);
        stringstream ss(linha);  // separa a linha em palavras
        int palavras = 0;
        string p;
        while (ss >> p) palavras++;
        cout << palavras << ": " << linha << '\n';
    }
}
