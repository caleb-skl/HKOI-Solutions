#include <immintrin.h>
#include <stdio.h>
#include <string.h>

int strcount(const char* s, const char* t, unsigned int slen, unsigned int tlen) {
  /* AVX2: for each block of 32 start positions, AND the byte-compare
     masks of s shifted by k against broadcast t[k], for every k in
     [0, tlen). A surviving byte lane is an occurrence at that start.
     Only starts i <= slen - tlen can match (beyond that the given
     code's strncmp hits the terminator), and the vector loop never
     reads past s[slen - 1]. The tail is finished with memcmp. */
  unsigned int limit, i;
  int ans = 0;
  if (tlen == 0 || tlen > slen) return 0;
  limit = slen - tlen;
  for (i = 0; i + 32 <= limit + 1; i += 32) {
    __m256i acc = _mm256_cmpeq_epi8(
        _mm256_loadu_si256((const __m256i*)(s + i)), _mm256_set1_epi8(t[0]));
    unsigned int k;
    for (k = 1; k < tlen; k++) {
      __m256i m = _mm256_cmpeq_epi8(
          _mm256_loadu_si256((const __m256i*)(s + i + k)), _mm256_set1_epi8(t[k]));
      acc = _mm256_and_si256(acc, m);
    }
    ans += __builtin_popcount((unsigned int)_mm256_movemask_epi8(acc));
  }
  for (; i <= limit; i++) ans += memcmp(s + i, t, tlen) == 0;
  return ans;
}

#ifndef ONLINE_JUDGE
char a[30001], b[33];
int main() {
  scanf("%s %s", a, b);
  printf("%d\n", strcount(a, b, strlen(a), strlen(b)));
  return 0;
}
#endif
