// Kompilieren mit:
//
// g++ -I../hdnum/ -o rohrleitungsnetzwerk rohrleitungsnetzwerk.cc
//
// Das setzt voraus, dass ihr Programm in einem Ordner parallel zur
// entpackten HDNum Bibliothek liegt.

#include <iostream>
#include <cstdlib>
#include "hdnum.hh"

using namespace std;


// Funktion zum Aufstellen der Matrix
template<class NumberType>
void flussMatrix( hdnum::DenseMatrix<NumberType> &A )
{
  int M( A.rowsize() );
  int N( A.colsize() );
  if(M!=N)
    HDNUM_ERROR("Matrix muss quadratisch sein!");
else{
  typedef double REAL;

  // Matrix initialisieren
  int n(std::sqrt(N + 1));

  hdnum::DenseMatrix<NumberType> B(2 * n * (n - 1), N);

  B[0][0] = -1;

  int k{ 0 };
  for(std::size_t i(1); i < B.rowsize() / 2; ++i)
  {
    B[i][k] = 1;
    B[i][k + 1] = -1;


    k = i % (n - 1) == (n - 2) ? k + 2 : k + 1;
  }

  k = n - 1;
  for(std::size_t i(B.rowsize() / 2); i < B.rowsize(); ++i)
  {
    B[i][k] = -1;

    if (k - n >= 0)
      B[i][k - n] = 1;
    
    k += 1;
  }

  A.mm(B.transpose(), B);
  
}
  // TODO Implementieren Sie hier das Aufstellen der Matrix des
  // Rohleitungsgleichungssystems
}


// Funktion zur Berechnung der Frobenius-Norm einer Matrix
template<class NumberType>
NumberType frobeniusNorm(const hdnum::DenseMatrix<NumberType> &A)
{
  // Error checking
  int M(A.rowsize());
  int N(A.colsize());
  if(M!=N)
    HDNUM_ERROR("Matrix muss quadratisch sein!");

  NumberType result=0.0;

  // TODO Implementieren Sie hier die Frobeniusnorm

  float Zwischensumme;
  for (int i = 0; i < N; i++)
  {
    for (int j = 0; j < N; j++)
    {
      Zwischensumme += std::pow(fabs(A(i,j)), 2);
    }
    result = sqrt(Zwischensumme);
    
  }
  
  return result;
}


// Funktion zur Berechnung des betragsgrößten Eigenwertes mit Potenzmethode
template<class NumberType>
NumberType maxEigenwert(const hdnum::DenseMatrix<NumberType> &A)
{
  // Error checking
  int M(A.rowsize());
  int N(A.colsize());
  if(M!=N)
    HDNUM_ERROR("Matrix muss quadratisch sein!");

  hdnum::Vector<NumberType> r(N);

  for(int i{ 0 }; i < N; ++i)
  {
    r[i] = 1;
  }

  int i{ 0 };
  while(i < N * M)
  {
    r = (A * r);
    r /= hdnum::norm(r);
    
    ++i;
  }

  NumberType lambda {((A * r) * r) / (r * r)};

  return lambda;
}

// Hauptprogramm

int main(int argc, char ** argv)
{

  // Anzahl der Knoten
  int N;
  std::cout << "Geben Sie ein N >= 3 ein " << std::endl;
  std::cin >> N;

  // Größe der Matrix
  const int n = N*N;
  const int m = 2*N*(N-1);

  std::cout << "Anzahl der Knoten: " << n << std::endl;
  std::cout << "Anzahl der Kanten " << m << std::endl;


  // Datentyp für die Matrix
  typedef double REAL;

  // Matrix initialisieren
  hdnum::DenseMatrix<REAL> A(n,n);

  // Pretty-printing einmal setzen für alle Matrizen
  A.scientific(false);
  A.width(15);

  flussMatrix(A);
  if (N<=4)
    std::cout << A << std::endl;

  // Bei Schwierigkeiten mit Teilaufgabe a) können Sie Teilaufgaben b)
  // und c) mit folgender Matrix testen
  int size_b = 4;
  hdnum::DenseMatrix<REAL> B(size_b,size_b);
  for (std::size_t i=0; i<size_b; ++i)
  {
    for (std::size_t j=0; j<size_b; ++j)
    {
      B[i][j] = i+j;
    }
  }


cout << "\nAufgabe b) (Frobeniusnorm)\n" << "\t" << frobeniusNorm(A) << endl;
cout << "\nAufgabe c) (Maximaler Eigenwert) \n " << "\t" << maxEigenwert(A) << endl;

  // TODO Geben Sie hier alle verfügbaren Matrixnormen von A (bzw. B)
  // sowie den maximalen Eigenwert aus
//  EinsNorm, Unendlich Norm
cout << "\nEinsNorm \n" << "\t" << A.norm_1() << endl;

cout << "\nUnendlichnorm \n" << "\t" << A.norm_infty() << endl;
  return 0;
}
