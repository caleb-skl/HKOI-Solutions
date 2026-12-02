#include <immintrin.h>
#include <stdio.h>
#include <math.h>

/* Trial division by primes only (the optimisation the task page
   itself benchmarks), with the integer % replaced by an exact
   double-quotient test: for prime p and x < 2^40, the double
   quotient q = x / p is correctly rounded, so floor(q) is the true
   quotient or one less; p divides x iff x - p*floor(q) is 0 or p.
   The check itself is exact 64-bit integer arithmetic. */
static int primes[100000];
static int nprimes = 0;

static void build_primes(void) {
  const int LIM = 1048576; /* 2^20 > sqrt(2^40) */
  static char comp[1048577];
  int i, j;
  for (i = 2; i <= LIM; i++) {
    if (!comp[i]) {
      primes[nprimes++] = i;
      if ((long long)i * i <= LIM)
        for (j = i * i; j <= LIM; j += i) comp[j] = 1;
    }
  }
}

void isprime(const long long* array, char* result, unsigned int len) {
  unsigned int i;
  if (nprimes == 0) build_primes();
  for (i = 0; i < len; i++) {
    long long x = array[i];
    long long m = (long long)sqrt((double)x);
    int k;
    result[i] = '1';
    if (x == 1) {
      result[i] = '0';
      continue;
    }
    for (k = 0; k < nprimes && primes[k] <= m; k++) {
      long long p = primes[k];
      long long f = (long long)((double)x / (double)p);
      long long r = x - p * f;
      if (r == 0 || r == p) {
        result[i] = '0';
        break;
      }
    }
  }
}

#ifndef ONLINE_JUDGE
long long a[2000];
char r[2001];
int main() {
  int n, i;
  scanf("%d", &n);
  for (i = 0; i < n; i++) {
    scanf("%lld", &a[i]);
  }
  isprime(a, r, n);
  printf("%s\n", r);
  return 0;
}
#endif
