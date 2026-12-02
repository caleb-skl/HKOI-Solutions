#include <immintrin.h>
#include <stdio.h>

int sum(const int* array, unsigned int len) {
  /* AVX2: four independent 8-wide accumulators hide add latency;
     unaligned loads since the caller gives no alignment guarantee. */
  __m256i acc0 = _mm256_setzero_si256();
  __m256i acc1 = _mm256_setzero_si256();
  __m256i acc2 = _mm256_setzero_si256();
  __m256i acc3 = _mm256_setzero_si256();
  unsigned int i = 0;
  for (; i + 32 <= len; i += 32) {
    acc0 = _mm256_add_epi32(acc0, _mm256_loadu_si256((const __m256i*)(array + i)));
    acc1 = _mm256_add_epi32(acc1, _mm256_loadu_si256((const __m256i*)(array + i + 8)));
    acc2 = _mm256_add_epi32(acc2, _mm256_loadu_si256((const __m256i*)(array + i + 16)));
    acc3 = _mm256_add_epi32(acc3, _mm256_loadu_si256((const __m256i*)(array + i + 24)));
  }
  for (; i + 8 <= len; i += 8)
    acc0 = _mm256_add_epi32(acc0, _mm256_loadu_si256((const __m256i*)(array + i)));
  acc0 = _mm256_add_epi32(_mm256_add_epi32(acc0, acc1), _mm256_add_epi32(acc2, acc3));
  __m128i lo = _mm256_castsi256_si128(acc0);
  __m128i hi = _mm256_extracti128_si256(acc0, 1);
  __m128i s128 = _mm_add_epi32(lo, hi);
  s128 = _mm_add_epi32(s128, _mm_shuffle_epi32(s128, 0x4E));
  s128 = _mm_add_epi32(s128, _mm_shuffle_epi32(s128, 0xB1));
  int s = _mm_cvtsi128_si32(s128);
  for (; i < len; i++) s += array[i];
  return s;
}

#ifndef ONLINE_JUDGE
int a[20000];
int main() {
  int n, i;
  scanf("%d", &n);
  for (i = 0; i < n; i++) {
    scanf("%d", &a[i]);
  }
  printf("%u\n", sum(a, n));
  return 0;
}
#endif
