#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<double> x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];

    double resposta = 1e9;
    // Raio necessário para cobrir todos os pontos com centro em (cx, cy).
    auto testa = [&](double cx, double cy) {
        double raio = 0;
        for (int i = 0; i < n; i++) {
            raio = max(raio, hypot(x[i] - cx, y[i] - cy));
        }
        resposta = min(resposta, raio);
    };

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            testa((x[i] + x[j]) / 2, (y[i] + y[j]) / 2);
            for (int k = j + 1; k < n; k++) {
                // Com i na origem, b e c são os outros dois pontos.
                double bx = x[j] - x[i], by = y[j] - y[i];
                double cx = x[k] - x[i], cy = y[k] - y[i];
                double d = 2 * (bx * cy - by * cx);
                if (d == 0) continue;  // alinhados
                double qb = bx * bx + by * by, qc = cx * cx + cy * cy;
                testa(x[i] + (cy * qb - by * qc) / d,
                      y[i] + (bx * qc - cx * qb) / d);
            }
        }
    }
    cout << fixed << setprecision(10) << resposta << '\n';
}
