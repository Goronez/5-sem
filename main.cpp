#include "jordan.h"
#include "solve.h"
#include <string>

using namespace std;

int main(int argc, char *argv[]) {
  if (argc < 4) {
    cout << "Введите: " << argv[0] << " n m k [filename]" << endl;
    return 0;
  }

  int n, m, k;
  try {
    n = stoi(argv[1]);
    m = stoi(argv[2]);
    k = stoi(argv[3]);
  } catch (...) {
    cout << "Ошибка получения значений аргументов." << endl;
    return 0;
  }

  char *filename = nullptr;
  if (k == 0) {
    if (argc < 5) {
      cout << "Нет имени файла для k=0." << endl;
      return 0;
    }
    filename = argv[4];
  }

  double *A = new double[n * n];
  double *b = new double[n];
  double *x = new double[n];

  int ret = 0;
  if (k == 0) {
    ret = read_matrix_from_file(filename, n, A);
  } else {
    ret = init_matrix_formula(k, n, A);
  }

  if (ret != 1) {
    cout << "Ошибка инициализации матрицы (код " << ret << ")." << endl;
    delete[] A;
    delete[] b;
    delete[] x;
    return ret;
  }

  init_vec(n, A, b);

  cout << "Исходная матрица (левый-верхний " << m << " на " << m
       << "):" << endl;
  print_matrix(n, m, A, b);
  cout << endl;

  clock_t start_time = clock();
  ret = solve_jordan(n, A, b, x);
  clock_t end_time = clock();

  if (ret != 1) {
    cout << "Невозможно решить систему. Код: " << ret << endl;
    delete[] A;
    delete[] b;
    delete[] x;
    return ret;
  }

  double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

  cout << "Вектор решения (первые " << m << " элементов):" << endl;
  print_vector(n, m, x);

  cout << "Выполнение заняло: " << fixed << setprecision(6) << time_taken
       << " секунд" << endl;

  if (k == 0) {
    read_matrix_from_file(filename, n, A);
  } else {
    init_matrix_formula(k, n, A);
  }
  init_vec(n, A, b);

  double residual = calc_residual(n, A, b, x);
  cout << "Невязка: " << scientific << setprecision(1) << residual << endl;

  double error = calc_error(n, x);
  cout << "Ошибка: " << scientific << setprecision(1) << error << endl;

  delete[] A;
  delete[] b;
  delete[] x;

  return 0;
}
