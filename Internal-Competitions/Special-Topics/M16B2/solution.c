#include <immintrin.h>
#include <stdio.h>
#include <string.h>

int dist(const char* s, const char* t, unsigned int len) {
  /* AVX2: compare 32 bytes at a time; each set bit in the compare
     mask is an equal byte, so differences = 32 - popcount(mask). */
  int d = 0;
  unsigned int i = 0;
  for (; i + 32 <= len; i += 32) {
    __m256i a = _mm256_loadu_si256((const __m256i*)(s + i));
    __m256i b = _mm256_loadu_si256((const __m256i*)(t + i));
    unsigned int mask = (unsigned int)_mm256_movemask_epi8(_mm256_cmpeq_epi8(a, b));
    d += 32 - __builtin_popcount(mask);
  }
  for (; i < len; i++) d += s[i] != t[i];
  return d;
}

#ifndef ONLINE_JUDGE
char s[20001], t[20001];
int main() {
  scanf("%s %s", s, t);
  int n = strlen(s);
  if (strlen(t) != n) {
    return 2;
  }
  printf("%u\n", dist(s, t, n));
  return 0;
}
#endif
