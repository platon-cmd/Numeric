#include <iostream>
#include <cmath>
#include "hdnum.hh"

template<typename T>
T lagrangeInterpolation (T x, hdnum::Vector<T>& x_i, hdnum::Vector<T>& y_i)
{
  std::size_t n{ x_i.size() };

  T result{ 0 };
  
  for(std::size_t i{ 0 }; i < n; ++i)
  {
    T temp{ y_i[i] };

    for(std::size_t j{ 0 }; j < n; ++j)
    {
      if (i != j)
      {
    temp *= (x - x_i[j]) / (x_i[i] - x_i[j]);
      }
    }

    result += temp;
  }

  return result;
}

template<typename T>
void interpolateFunction(T func(T))
{
  std::vector<T> n{ 5, 10, 20 };

  for(std::size_t i{ 0 }; i < n.size(); ++i)
  {
    std::cout << "n = " << n[i] << ":\n\n";
    
    hdnum::Vector<T> x_i(n[i] + 1);
    hdnum::Vector<T> y_i(n[i] + 1);

    T h = static_cast<T>(2) / n[i];

    for(int j{ 0 }; j <= n[i]; ++j)
    {
      x_i[j] = -1 + j * h;
      y_i[j] = func(x_i[j]);

      // std::cout << x_i[j] << ' ' << y_i[j] << '\n';
    }

    T n2 = 1000;

    hdnum::Vector<T> x2(n2);
    hdnum::Vector<T> y2(n2);

    T s = static_cast<T>(2) / (n2 - 1);

    for(std::size_t j{ 0 }; j < n2; ++j)
    {
      x2[j] = -1 + j * s;
      y2[j] = lagrangeInterpolation(x2[j], x_i, y_i);

       std::cout << x2[j] << ' ' << y2[j] << '\n';
    }

    std::cout << '\n';
  }
}

double f1(double x)
{
  return 1 / (1 + std::pow(x, 2));
}

double f2(double x)
{
  return std::sqrt(std::abs(x));
}

int main()
{
  hdnum::Vector<double> x_i{ 1, 2, 3 };
  hdnum::Vector<double> y_i{ 1, 4, 9 };

  std::cout << lagrangeInterpolation(static_cast<double>(6), x_i, y_i) << "\n\n";

  interpolateFunction<double>(f1);
  
  return 0;
}