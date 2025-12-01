#include "solve.h"
#include <cmath>

using namespace std;

double f(int k, int n, int i, int j) {
  if (k == 1) {
    return n - max(i, j) + 1;
  } else if (k == 2) {
    return max(i, j);
  } else if (k == 3) {
    return abs(i - j);
  } else if (k == 4) {
    return 1.0 / (i + j - 1);
  }
  return 0.0;
}

int read_matrix_from_file(const char *filename, int n, double *A) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    return 0;
  };

  for (int i = 0; i < n * n; ++i) {
    if (fscanf(fp, "%lf", &A[i]) != 1) {
      fclose(fp);
      return 0;
    }
  }
  fclose(fp);
  return 1;
}

int init_matrix_formula(int k, int n, double *A) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      A[i * n + j] = f(k, n, i + 1, j + 1);
    }
  }
  return 1;
}

void init_vec(int n, const double *A, double *b) {
  for (int i = 0; i < n; ++i) {
    double sum = 0.0;
    for (int k = 0; k < (n + 1) / 2; ++k) {
      int col_idx = 2 * k;
      if (col_idx < n) {
        sum += A[i * n + col_idx];
      }
    }
    b[i] = sum;
  }
}

void print_matrix(int n, int m, const double *A, const double *b) {
  int print_rows = (m < n) ? m : n;
  int print_cols = (m < n) ? m : n;

  for (int i = 0; i < print_rows; ++i) {
    for (int j = 0; j < print_cols; ++j) {
      cout << " " << scientific << setw(10) << setprecision(1) << A[i * n + j];
    }
    cout << endl;
  }
}

void print_vector(int n, int m, const double *x) {
  int print_size = (m < n) ? m : n;
  for (int i = 0; i < print_size; ++i) {
    cout << " " << scientific << setw(10) << setprecision(1) << x[i];
  }
  cout << endl;
}

double calc_norm(int n, const double *v) {
  double norm = 0.0;
  for (int i = 0; i < n; ++i) {
    norm += fabs(v[i]) * fabs(v[i]);
  }
  norm = sqrt(norm);
  return norm;
}

double calc_residual(int n, const double *A, const double *b, const double *x) {
  double *temp_Ax = new double[n];

  // Ax
  for (int i = 0; i < n; ++i) {
    double s = 0.0;
    for (int j = 0; j < n; ++j) {
      s += A[i * n + j] * x[j];
    }
    temp_Ax[i] = s;
  }

  // Ax - b
  for (int i = 0; i < n; ++i) {
    temp_Ax[i] -= b[i];
  }

  double norm_diff = calc_norm(n, temp_Ax);
  double norm_b = calc_norm(n, b);

  delete[] temp_Ax;

  if (norm_b < 1e-15) {
    return 0.0;
  }
  return norm_diff / norm_b;
}

double calc_error(int n, double *x) {
  double *xr = new double[n];
  for (int i = 0; i < n; i++) {
    xr[i] = (i % 2 == 0) ? 1.0 : 0.0;
    x[i] -= xr[i];
  }

  double error = calc_norm(n, x);
  // for (int i = 0; i < n; i++) {
  //     error += calc_norm(x[i] - xr[i]);
  // }

  delete[] xr;
  return error;
}
