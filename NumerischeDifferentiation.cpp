#include <iostream>
#include "hdnum.hh"
#include <cmath>

void diff_sinh(double h[], double sinh_res[], const int& count, const double& x){
    for (int i = 0; i < count; ++i) {
        double temp;
        temp = ( std::sinh(x+h[i]) - 2*std::sinh(x) + sinh(x-h[i]) ) / pow(h[i],2);
        sinh_res[i] = temp;
    }
}

void fill_h(double h[], const int& count){
    for (int i = 0; i < count; ++i) {
        double temp;
        auto min_i = (double) -i;

        temp = pow(2,min_i);
        h[i] = temp;
    }
}

int main() {
    const int count = 20;
    const double x = 0.6;
    const double result = 0.6366535821482;
    double h[count];
    double sinh_res[count];

    fill_h(h, count);
    diff_sinh(h, sinh_res, count, x);

    for (int i = 0; i < count; ++i) {
        std::cout << "i: " << i+1 << std::endl;
        std::cout << std::setprecision(13) << "sinh(): " << sinh_res[i] << std::endl;
        std::cout << std::setprecision(13) << "Fehler: " << sinh_res[i] - result << std::endl;
        std::cout << std::setprecision(13) << "h: " << h[i] << std::endl;
        std::cout << std::endl;
    }
}