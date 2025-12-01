#ifndef SOLVE_H
#define SOLVE_H
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

int read_matrix_from_file(const char *filename, int n, double *A);
int init_matrix_formula(int k, int n, double *A);
void init_vec(int n, const double *A, double *b);
void print_matrix(int n, int m, const double *A, const double *b);
void print_vector(int n, int m, const double *x);
double calc_norm(int n, const double *v);
double calc_residual(int n, const double *A, const double *b, const double *x);
double calc_error(int n, double *x);

#endif // !DEBUG
