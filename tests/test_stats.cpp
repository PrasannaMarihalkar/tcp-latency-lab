#include "stats.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#define CHECK(cond) do {                                                     \
    if (!(cond)) {                                                           \
        std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        std::exit(1);                                                        \
    }                                                                        \
} while (0)

static void test_empty_stats_safe() {
    LatencyStats s;
    s.finalize();
    CHECK(s.count() == 0);
    CHECK(s.min() == 0);
    CHECK(s.max() == 0);
    CHECK(s.mean() == 0.0);
    CHECK(s.stddev() == 0.0);
    CHECK(s.percentile(0.0) == 0);
    CHECK(s.percentile(50.0) == 0);
    CHECK(s.percentile(99.0) == 0);
    std::printf("[PASS] test_empty_stats_safe\n");
}

static void test_percentiles_and_mean() {
    LatencyStats s;
    for (int64_t v = 10; v <= 100; v += 10) {
        s.record(v);
    }
    s.finalize();
    CHECK(s.count() == 10);
    CHECK(s.min() == 10);
    CHECK(s.max() == 100);
    CHECK(std::fabs(s.mean() - 55.0) < 1e-9);
    CHECK(s.percentile(0.0) == 10);
    CHECK(s.percentile(50.0) == 50);
    CHECK(s.percentile(90.0) == 90);
    CHECK(s.percentile(100.0) == 100);
    std::printf("[PASS] test_percentiles_and_mean\n");
}

int main() {
    test_empty_stats_safe();
    test_percentiles_and_mean();
    std::printf("All tcp-latency-lab unit tests passed.\n");
    return 0;
}
