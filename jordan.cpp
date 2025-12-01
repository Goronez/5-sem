#include "jordan.h"

using namespace std;

int solve_jordan(int n, double *A, double *b, double *x) {
  for (int i = 0; i < n; ++i) {
    x[i] = b[i];
  }

  for (int k = 0; k < n; ++k) {
    // выбираем главный элемент в k-м столбце
    double max_val = fabs(A[k * n + k]);
    int pivot = k;
    for (int i = k + 1; i < n; ++i) {
      double val = fabs(A[i * n + k]);
      if (val > max_val) {
        max_val = val;
        pivot = i;
      }
    }

    // if (max_val < 1e-15) {
    //   return 0;
    // }

    // переставляем строки
    if (pivot != k) {
      for (int j = k; j < n; ++j) {
        swap(A[k * n + j], A[pivot * n + j]);
        // double temp = A[k * n + j];
        // A[k * n + j] = A[pivot * n + j];
        // A[pivot * n + j] = temp;
      }
      swap(x[k], x[pivot]);
      // double temp_vec = x[k];
      // x[k] = x[pivot];
      // x[pivot] = temp_vec;
    }

    // делим
    double diag = A[k * n + k];

    for (int j = k; j < n; ++j) {
      A[k * n + j] /= diag;
    }
    x[k] /= diag;

    // обнуляем столбец
    for (int i = 0; i < n; ++i) {
      if (i != k) {
        double factor = A[i * n + k];
        for (int j = k; j < n; ++j) {
          A[i * n + j] -= factor * A[k * n + j];
        }
        x[i] -= factor * x[k];
      }
    }
  }

  return 1;
}
