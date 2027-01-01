#include <bits/stdc++.h>
using namespace std;

int main() {
    double a, b, h, m;
    cin >> a >> b >> h >> m;
    // Ângulos a partir do 12, em graus.
    double horas = 30 * h + 0.5 * m;
    double minutos = 6 * m;
    double angulo = (horas - minutos) * acos(-1.0) / 180;
    double quadrado = a * a + b * b - 2 * a * b * cos(angulo);
    cout << fixed << setprecision(12) << sqrt(quadrado) << '\n';
}
