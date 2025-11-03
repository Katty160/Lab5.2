#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// ---------------------------------------------------------
// Функція для обчислення наступного доданка ряду рекурентно
// ---------------------------------------------------------
double nextTerm(double prevTerm, int n, double x) {
    // t_n = t_(n-1) * ((2n - 1)^2 * x^2) / (2n * (2n + 1))
    double numerator = pow((2.0 * n - 1), 2.0) * x * x;
    double denominator = 2.0 * n * (2.0 * n + 1.0);
    return prevTerm * numerator / denominator;
}

// ---------------------------------------------------------
// Функція для обчислення суми ряду arcsin(x)
// Повертає значення суми і кількість доданків через параметр
// ---------------------------------------------------------
double taylorArcsin(double x, double eps, int& termsCount) {
    double term = x;     // перший доданок
    double sum = term;   // початкова сума
    int n = 1;

    while (fabs(term) > eps) {
        term = nextTerm(term, n, x);
        sum += term;
        n++;
    }

    termsCount = n;
    return sum;
}

// ---------------------------------------------------------
// Головна функція
// ---------------------------------------------------------
int main() {
    double xStart, xEnd, dx, eps;

    cout << "Enter xstart: ";
    cin >> xStart;
    cout << "Enter xend: ";
    cin >> xEnd;
    cout << "Enter dx: ";
    cin >> dx;
    cout << "Enter eps: ";
    cin >> eps;

    cout << "\n";
    cout << setw(10) << "x"
        << setw(18) << "asin(x)"
        << setw(18) << "S(x)"
        << setw(10) << "N" << endl;
    cout << string(58, '-') << endl;

    for (double x = xStart; x <= xEnd + 1e-12; x += dx) {
        int n = 0;
        double s = taylorArcsin(x, eps, n);
        double f = asin(x); // стандартна функція з cmath

        cout << fixed << setprecision(6)
            << setw(10) << x
            << setw(18) << f
            << setw(18) << s
            << setw(10) << n << endl;
    }

    return 0;
}

