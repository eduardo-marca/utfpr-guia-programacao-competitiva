// Lê n e as n notas de uma turma; imprime a soma e quantas notas ficaram
// acima da média. Programa completo, com as linhas do início, que nos
// outros códigos ficam no template.
#include <bits/stdc++.h>
using namespace std;

// Quantas notas são maiores que soma / n, sem usar números reais.
int acima_da_media(const vector<int>& notas, long long soma) {
    long long n = notas.size();
    int quantas = 0;
    for (int x : notas) {
        if (x * n > soma) quantas++;    // o mesmo que x > soma / n
    }
    return quantas;
}

int main() {
    int n;
    cin >> n;                           // primeiro, a quantidade
    vector<int> notas(n);               // depois, um vetor desse tamanho
    long long soma = 0;
    for (int i = 0; i < n; i++) {
        cin >> notas[i];
        soma += notas[i];
    }
    cout << soma << ' ' << acima_da_media(notas, soma) << '\n';
}
