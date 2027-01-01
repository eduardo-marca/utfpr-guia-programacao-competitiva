#include <bits/stdc++.h>
using namespace std;

int main() {
    double a, b, d;
    cin >> a >> b >> d;
    double angulo = d * acos(-1.0) / 180;  // graus para radianos
    double c = cos(angulo), s = sin(angulo);
    cout << fixed << setprecision(10);
    cout << a * c - b * s << ' ' << a * s + b * c << '\n';
}
