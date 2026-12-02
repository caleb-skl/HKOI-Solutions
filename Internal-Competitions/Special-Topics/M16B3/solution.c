#include <immintrin.h>
#include <stdio.h>

float circle(const float* x, const float* y, unsigned int len) {
  /* AVX: track the max of x[i]^2 + y[i]^2 with two independent
     accumulators; max is exact in any order, so vectorising the
     reduction does not change the result beyond the single
     rounding of each product/sum, well inside the 1e-6 tolerance. */
  __m256 best0 = _mm256_setzero_ps();
  __m256 best1 = _mm256_setzero_ps();
  unsigned int i = 0;
  for (; i + 16 <= len; i += 16) {
    __m256 xa = _mm256_loadu_ps(x + i);
    __m256 ya = _mm256_loadu_ps(y + i);
    __m256 ra = _mm256_add_ps(_mm256_mul_ps(xa, xa), _mm256_mul_ps(ya, ya));
    best0 = _mm256_max_ps(best0, ra);
    __m256 xb = _mm256_loadu_ps(x + i + 8);
    __m256 yb = _mm256_loadu_ps(y + i + 8);
    __m256 rb = _mm256_add_ps(_mm256_mul_ps(xb, xb), _mm256_mul_ps(yb, yb));
    best1 = _mm256_max_ps(best1, rb);
  }
  for (; i + 8 <= len; i += 8) {
    __m256 xa = _mm256_loadu_ps(x + i);
    __m256 ya = _mm256_loadu_ps(y + i);
    __m256 ra = _mm256_add_ps(_mm256_mul_ps(xa, xa), _mm256_mul_ps(ya, ya));
    best0 = _mm256_max_ps(best0, ra);
  }
  __m256 best = _mm256_max_ps(best0, best1);
  __m128 lo = _mm256_castps256_ps128(best);
  __m128 hi = _mm256_extractf128_ps(best, 1);
  __m128 m = _mm_max_ps(lo, hi);
  m = _mm_max_ps(m, _mm_shuffle_ps(m, m, 0x4E));
  m = _mm_max_ps(m, _mm_shuffle_ps(m, m, 0xB1));
  float d = _mm_cvtss_f32(m);
  for (; i < len; i++) {
    float a = x[i] * x[i] + y[i] * y[i];
    if (a > d) d = a;
  }
  return 3.14159265359f * d;
}

#ifndef ONLINE_JUDGE
float x[20000], y[20000];
int main() {
  int n, i;
  scanf("%d", &n);
  for (i = 0; i < n; i++) {
    scanf("%f %f", &x[i], &y[i]);
  }
  printf("%.3f\n", circle(x, y, n));
  return 0;
}
#endif
