/* p1.txt translated to C */
#include <stdio.h>
#include <stdlib.h>

/* + - * wrap around on overflow (64 bit two's complement), as the language says */
static long long dsl_add(long long a, long long b) { return (long long)((unsigned long long)a + (unsigned long long)b); }
static long long dsl_mul(long long a, long long b) { return (long long)((unsigned long long)a * (unsigned long long)b); }

/* SIMILARITY: greatest common divisor */
static long long dsl_gcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

/* DIFF: least common multiple */
static long long dsl_lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    long long l = dsl_mul(a / dsl_gcd(a, b), b);
    return l < 0 ? -l : l;
}

/* integer power, a negative exponent gives 0 (no fractions in NUMBER).
   done on unsigned so an overflow wraps around instead of being undefined,
   and the base is only squared when it is still needed */
static long long dsl_pow(long long base, long long exp) {
    if (exp < 0) return 0;
    unsigned long long result = 1;
    unsigned long long b = (unsigned long long)base;
    while (exp > 0) {
        if (exp & 1) result *= b;
        exp >>= 1;
        if (exp > 0) b *= b;
    }
    return (long long)result;
}

/* STATS: power sum x^y + y^x */
static long long dsl_stats(long long x, long long y) {
    return dsl_add(dsl_pow(x, y), dsl_pow(y, x));
}

static long long read_number(void) {
    long long v;
    if (scanf("%lld", &v) != 1) {
        fprintf(stderr, "runtime error: expected a number\n");
        exit(1);
    }
    return v;
}

/* CREATE compare_power_and_lcm FROM x AND y TOO */
const char *compare_power_and_lcm(long long x, long long y) {
    if (dsl_stats(x, y) > dsl_lcm(x, y)) {
        return "Power sum is larger";
    } else {
        return "LCM is larger or equal";
    }
}

int main(void) {
    long long m = 0;
    long long n = 0;
    m = read_number();
    n = read_number();
    return 0;
}
