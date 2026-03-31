#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
void test1(int n, double** b, double* a, double* sum) {
    for (int i = 0; i < n; i++) {
        sum[i] = 0.0;
        for (int j = 0; j < n; j++) {
            sum[i] += b[j][i] * a[j];
        }
    }
}
void test2(int n, double** b, double* a, double* sum) {
    for (int i = 0; i < n; i++) sum[i] = 0.0;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            sum[i] += b[j][i] * a[j];
        }
    }
}
double test3(int n, double* a) {
    double sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    return sum;
}
double test4(int n, double* a) {
    double sum1 = 0, sum2 = 0;
    for (int i = 0; i < n; i += 2) {
        sum1 += a[i];
        sum2 += a[i + 1];
    }
    return sum1 + sum2;
}
void test5(int n, double** b, double* a, double* sum) {
    for (int i = 0; i < n; i++) sum[i] = 0.0;
    for (int j = 0; j < n; j++) {
        int i;
        for (i = 0; i < n - 3; i += 4) {
            sum[i] += b[j][i] * a[j];
            sum[i + 1] += b[j][i + 1] * a[j];
            sum[i + 2] += b[j][i + 2] * a[j];
            sum[i + 3] += b[j][i + 3] * a[j];
        }
        for (; i < n; i++) sum[i] += b[j][i] * a[j];
    }
}
double test6(int n, double* a) {
    double s1 = 0, s2 = 0, s3 = 0, s4 = 0;
    for (int i = 0; i < n; i += 8) {
        s1 += a[i]; s2 += a[i + 1]; s3 += a[i + 2]; s4 += a[i + 3];
        s1 += a[i + 4]; s2 += a[i + 5]; s3 += a[i + 6]; s4 += a[i + 7];
    }
    return s1 + s2 + s3 + s4;
}
int main() {
    int n = 2000;//n可调节
    double** b = new double* [n];
    for (int i = 0; i < n; i++) {
        b[i] = new double[n];
        for (int j = 0; j < n; j++) b[i][j] = 1.0;
    }
    double* a = new double[n];
    double* sum = new double[n];
    for (int i = 0; i < n; i++) a[i] = 1.0;

    auto start = chrono::high_resolution_clock::now();
    test1(n, b, a, sum);
    auto end = chrono::high_resolution_clock::now();
    cout << "n*n矩阵平凡耗时: " << chrono::duration<double>(end - start).count() << endl;

    start = chrono::high_resolution_clock::now();
    test2(n, b, a, sum);
    end = chrono::high_resolution_clock::now();
    cout << "n*n矩阵优化耗时: " << chrono::duration<double>(end - start).count() << endl;

    start = chrono::high_resolution_clock::now();
    test3(n, a);
    end = chrono::high_resolution_clock::now();
    cout << "n个数求和平凡耗时: " << chrono::duration<double>(end - start).count() << endl;

    start = chrono::high_resolution_clock::now();
    test4(n, a);
    end = chrono::high_resolution_clock::now();
    cout << "n个数求和优化耗时: " << chrono::duration<double>(end - start).count() << endl;
    start = chrono::high_resolution_clock::now();

    test5(n, b, a, sum);
    end = chrono::high_resolution_clock::now();
    cout << "n*n矩阵的循环展开优化耗时: " << chrono::duration<double>(end - start).count() << endl;

    start = chrono::high_resolution_clock::now();
    test6(n, a);
    end = chrono::high_resolution_clock::now();
    cout << "n个数求和的循环展开优化耗时: " << chrono::duration<double>(end - start).count() << endl;

    return 0;
}