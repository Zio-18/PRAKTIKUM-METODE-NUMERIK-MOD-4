#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double f(double t) {
    return (4*t - pow(t,3)) * exp(t*t);
}

double fprime(double t) {

    double A = (4 - 3*t*t);
    double B = (4*t - t*t*t) * (2*t);
    return (A + B) * exp(t*t);
}

double simpson(double a, double b, int n) {
    if (n % 2 != 0) n++;            
    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; i++) {
        double x = a + i*h;
        if (i % 2 == 0) sum += 2 * f(x);
        else sum += 4 * f(x);
    }

    return sum * h / 3.0;
}

int main() {
    double x = 0.5;
    double h_list[3] = {0.01, 0.001, 0.0001};

    cout << fixed << setprecision(10);

    cout << "=== TURUNAN PERTAMA ===\n";
    double trueVal = fprime(x);
    cout << "Nilai turunan analitik (benar): " << trueVal << "\n\n";

    for (double h : h_list) {
        double forward = (f(x+h) - f(x)) / h;
        double central = (f(x+h) - f(x-h)) / (2*h);

        cout << "h = " << h << "\n";
        cout << "  Forward diff = " << forward
             << "   Error = " << fabs(forward - trueVal) << "\n";
        cout << "  Central diff = " << central
             << "   Error = " << fabs(central - trueVal) << "\n\n";
    }

    cout << "\n=== INTEGRAL SIMPSON 1/3 dari 0 s.d 1 ===\n";
    int N_list[3] = {10, 100, 1000};
    double trueInt = simpson(0, 1, 1000000);
    cout << "Nilai acuan (mendekati benar): " << trueInt << "\n\n";

    for (int N : N_list) {
        double val = simpson(0, 1, N);
        cout << "N = " << N
             << "   Integral = " << val
             << "   Error = " << fabs(val - trueInt) << "\n";
    }

    return 0;
}
