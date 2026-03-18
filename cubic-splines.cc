q#include <cmath>
#include <iostream>

#include "hdnum.hh"

template <typename T>
void getCubicSpline (hdnum::Vector<T>& x, hdnum::Vector<T>& y,
                     hdnum::Vector<T>& a0, hdnum::Vector<T>& a1,
                     hdnum::Vector<T>& a2, hdnum::Vector<T>& a3) {
    const std::size_t n {x.size()};

    hdnum::DenseMatrix<T> m (n - 2, n - 2);
    hdnum::Vector<T> d (n - 2);
    hdnum::Vector<T> a2Temp (n - 2);

    // a0
    for (std::size_t i {0}; i < n - 1; ++i) {
        a0[i] = y[i];
    }

    // a2
    for (std::size_t i {1}; i < n - 1; ++i) {
        T hi {x[i] - x[i - 1]};
        T hi1 {x[i + 1] - x[i]};

        m[i - 1][i - 1] = 2 * (hi + hi1);

        if (i > 1) m[i - 1][i - 2] = hi;
        if (i < n - 2) m[i - 1][i] = hi1;

        d[i - 1] = 3 * (((y[i + 1] - y[i]) / hi1) - ((y[i] - y[i - 1]) / hi));
    }

    hdnum::linsolve (m, a2Temp, d);

    a2[0] = 0;
    for (std::size_t i {1}; i < n - 1; ++i) {
        a2[i] = a2Temp[i - 1];
    }

    // a1
    for (std::size_t i {1}; i < n; ++i) {
        T hi {x[i] - x[i - 1]};

        a1[i - 1] =
            ((y[i] - y[i - 1]) / hi) + (hi / 3) * ((2 * a2[i]) + a2[i - 1]);
    }

    // a3
    for (std::size_t i {1}; i < n; ++i) {
        T hi {x[i] - x[i - 1]};

        a3[i - 1] = (a2[i] - a2[i - 1]) / (3 * hi);
    }
}

template <typename T>
void evaluateCubicSpline (hdnum::Vector<T>& x, T p, hdnum::Vector<T>& a0,
                          hdnum::Vector<T>& a1, hdnum::Vector<T>& a2,
                          hdnum::Vector<T>& a3) {
    std::size_t i {0};
    while (i < x.size()) {
        if (x[i] > p) break;

        ++i;
    }

    T value {a0[i] + a1[i] * (p - x[i]) + a2[i] * std::pow (p - x[i], 2) +
             a3[i] * std::pow (p - x[i], 3)};

    std::cout << value;
}

int main() {
    hdnum::Vector<double> x {3.75, 3.75, 2.25, 1.25, 0.25,  0.75, 4.0,
                             5.5,  6.25, 9.0,  12.5, 12.75, 12.25};
    hdnum::Vector<double> y {0.25, 1.5,  3.25, 4.25, 4.65, 4.83, 2.5,
                             3.25, 3.65, 3.0,  1.25, 2.15, 3.5};

    hdnum::Vector<double> t (12);
    t[0] = 0;

    for (std::size_t i {1}; i < t.size(); ++i) {
        t[i] = t[i - 1] + std::sqrt (std::pow (x[i] - x[i - 1], 2) +
                                     std::pow (y[i] - y[i - 1], 2));
    }

    hdnum::Vector<double> xa0 (x.size() - 1);
    hdnum::Vector<double> xa1 (x.size() - 1);
    hdnum::Vector<double> xa2 (x.size() - 1);
    hdnum::Vector<double> xa3 (x.size() - 1);
    hdnum::Vector<double> ya0 (x.size() - 1);
    hdnum::Vector<double> ya1 (x.size() - 1);
    hdnum::Vector<double> ya2 (x.size() - 1);
    hdnum::Vector<double> ya3 (x.size() - 1);

    getCubicSpline (t, x, xa0, xa1, xa2, xa3);
    getCubicSpline (t, y, ya0, ya1, ya2, ya3);

    for (std::size_t j {0}; j <= 100; ++j) {
        double p {(t[11] / 100) * j};

        evaluateCubicSpline (t, p, xa0, xa1, xa2, xa3);
        std::cout << ' ';
        evaluateCubicSpline (t, p, ya0, ya1, ya2, ya3);
        std::cout << '\n';
    }

    return 0;
}
