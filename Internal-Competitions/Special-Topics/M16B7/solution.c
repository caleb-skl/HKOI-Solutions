#include <immintrin.h>
#include <stdio.h>
#include <math.h>

float correl(const float* x, const float* y, unsigned int len) {
  /* AVX: the five sums are accumulated in double precision (four
     lanes each), so the result is at least as accurate as the given
     float code - the tolerance is an absolute error of 0.001 - while
     the vectorised FMA-free multiply-adds give the speed. */
  __m256d vsx = _mm256_setzero_pd(), vsy = _mm256_setzero_pd();
  __m256d vsxx = _mm256_setzero_pd(), vsyy = _mm256_setzero_pd(), vsxy = _mm256_setzero_pd();
  unsigned int i = 0;
  for (; i + 8 <= len; i += 8) {
    __m256 xf = _mm256_loadu_ps(x + i);
    __m256 yf = _mm256_loadu_ps(y + i);
    __m256d x0 = _mm256_cvtps_pd(_mm256_castps256_ps128(xf));
    __m256d x1 = _mm256_cvtps_pd(_mm256_extractf128_ps(xf, 1));
    __m256d y0 = _mm256_cvtps_pd(_mm256_castps256_ps128(yf));
    __m256d y1 = _mm256_cvtps_pd(_mm256_extractf128_ps(yf, 1));
    vsx = _mm256_add_pd(vsx, _mm256_add_pd(x0, x1));
    vsy = _mm256_add_pd(vsy, _mm256_add_pd(y0, y1));
    vsxx = _mm256_add_pd(vsxx, _mm256_add_pd(_mm256_mul_pd(x0, x0), _mm256_mul_pd(x1, x1)));
    vsyy = _mm256_add_pd(vsyy, _mm256_add_pd(_mm256_mul_pd(y0, y0), _mm256_mul_pd(y1, y1)));
    vsxy = _mm256_add_pd(vsxy, _mm256_add_pd(_mm256_mul_pd(x0, y0), _mm256_mul_pd(x1, y1)));
  }
  double sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
  {
    double buf[4];
    _mm256_storeu_pd(buf, vsx); sx = buf[0] + buf[1] + buf[2] + buf[3];
    _mm256_storeu_pd(buf, vsy); sy = buf[0] + buf[1] + buf[2] + buf[3];
    _mm256_storeu_pd(buf, vsxx); sxx = buf[0] + buf[1] + buf[2] + buf[3];
    _mm256_storeu_pd(buf, vsyy); syy = buf[0] + buf[1] + buf[2] + buf[3];
    _mm256_storeu_pd(buf, vsxy); sxy = buf[0] + buf[1] + buf[2] + buf[3];
  }
  for (; i < len; i++) {
    sx += x[i];
    sy += y[i];
    sxy += (double)x[i] * y[i];
    sxx += (double)x[i] * x[i];
    syy += (double)y[i] * y[i];
  }
  {
    double numer = len * sxy - sx * sy;
    double denom = sqrt(len * sxx - sx * sx) * sqrt(len * syy - sy * sy);
    return (float)(numer / denom);
  }
}

#ifndef ONLINE_JUDGE
float x[100000], y[100000];
int main() {
  int n, i;
  scanf("%d", &n);
  for (i = 0; i < n; i++) {
    scanf("%f", &x[i]);
  }
  for (i = 0; i < n; i++) {
    scanf("%f", &y[i]);
  }
  printf("%.4f\n", correl(x, y, n));
  return 0;
}
#endif
