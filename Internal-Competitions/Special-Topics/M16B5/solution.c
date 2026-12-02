#include <immintrin.h>
#include <stdio.h>
#include <string.h>

/* C(n, i) mod 1,000,000,007 for all i, in O(n): factorials plus one
   modular inverse (the modulus is prime and n < modulus, so n! is
   invertible). Produces exactly the values of the given O(n^2)
   Pascal recurrence. */
int t[100001];
static long long invfact[100001];

static long long modpow(long long a, long long e) {
  long long r = 1;
  while (e) {
    if (e & 1) r = r * a % 1000000007LL;
    a = a * a % 1000000007LL;
    e >>= 1;
  }
  return r;
}

void ncr(int n, int* result) {
  int i;
  t[0] = 1;
  for (i = 1; i <= n; i++) t[i] = (long long)t[i - 1] * i % 1000000007LL;
  invfact[n] = modpow(t[n], 1000000005LL);
  for (i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % 1000000007LL;
  for (i = 0; i <= n; i++)
    result[i] = (int)((long long)t[n] * invfact[i] % 1000000007LL * invfact[n - i] % 1000000007LL);
}

#ifndef ONLINE_JUDGE
int a[100001];
int main() {
  int n, i;
  scanf("%d", &n);
  ncr(n, a);
  for (i = 0; i <= n; i++) {
    printf("%d%c", a[i], i == n ? '\n' : ' ');
  }
  return 0;
}
#endif
