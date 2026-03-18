#include <iostream>
#include "hdnum.hh"

template<typename NUMBER>
void solveLeastSquares( hdnum::DenseMatrix<NUMBER>& A, 
                        hdnum::Vector<NUMBER>& b, 
                        hdnum::Vector<NUMBER>& x )
{
    hdnum::DenseMatrix AT = A.transpose();
    hdnum::DenseMatrix A_new = AT*A;
    hdnum::Vector b_new = AT*b;
    hdnum::linsolve(A_new, x, b_new);
}