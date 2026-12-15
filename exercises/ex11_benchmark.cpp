#include "array.h"

#include <algorithm>   // std::sort
#include <chrono>      // 计时
#include <vector>      // 存 5 次的时间

// ===== 朴素矩阵乘（i-j-k），n 是矩阵边长 =====
void matmul_naive(const Array<float>& A,
                  const Array<float>& B,
                  Array<float>& C, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            float sum = 0.0f;
            for (int k = 0; k < n; ++k) {
                sum += *(A.data + i * n + k) * *(B.data + k * n + j);
            }
            *(C.data + i * n + j) = sum;
        }
    }
}

// ===== 验证：全 1 矩阵相乘，每个元素应等于 n =====
bool verify_all_ones(const Array<float>& C, int n) {
    for (int i = 0; i < C.size; ++i) {
        if (C.data[i] != static_cast<float>(n)) {
            printf("验证失败：C[%d] = %f，应为 %d\n", i, C.data[i], n);
            return false;
        }
    }
    return true;
}

// ===== 对规模 n 做一次完整基准测试 =====
void benchmark(int n) {
    Array<float> A(n * n, 1.0f);
    Array<float> B(n * n, 1.0f);
    Array<float> C(n * n, 0.0f);

    using Clock = std::chrono::steady_clock;

    // warmup：跑一次，不测时
    matmul_naive(A, B, C, n);

    // 正式测量 5 次
    const int RUNS = 5;
    std::vector<double> times;
    times.reserve(RUNS);

    for (int r = 0; r < RUNS; ++r) {
        auto t0 = Clock::now();
        matmul_naive(A, B, C, n);
        auto t1 = Clock::now();

        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        times.push_back(ms);
        printf("  第 %d 次: %.2f ms\n", r + 1, ms);
    }

    // 中位数：排序后取中间
    std::sort(times.begin(), times.end());
    double median = times[RUNS / 2];

    // GFLOPS = 运算量 / 时间
    double total_ops = 2.0 * n * n * n;
    double gflops = total_ops / (median * 1e6);

    printf("  N=%-5d 中位数 %.2f ms  运算量 %.0f  %.3f GFLOPS\n\n",
           n, median, total_ops, gflops);
}

int main() {
    // ---- 小规模验证 ----
    const int SMALL = 4;
    {
        Array<float> A(SMALL * SMALL, 1.0f);
        Array<float> B(SMALL * SMALL, 1.0f);
        Array<float> C(SMALL * SMALL, 0.0f);

        matmul_naive(A, B, C, SMALL);

        if (!verify_all_ones(C, SMALL)) {
            printf("验证失败，终止\n");
            return 1;
        }
        printf("验证通过（%dx%d 全 1，每元素 = %d）\n\n", SMALL, SMALL, SMALL);
    }

    // ---- 大规模基准 ----
    benchmark(256);
    benchmark(1024);

    return 0;
}