// Imprime números reais com quantidade fixa de casas decimais.
int main() {
    double a, b;
    cin >> a >> b;
    cout << fixed << setprecision(3);  // vale para todas as saídas seguintes
    cout << a / b << '\n';
    cout << setprecision(0) << a / b << '\n';  // arredonda: sem casas
    printf("%.2f\n", a / b);  // equivalente com printf
}
