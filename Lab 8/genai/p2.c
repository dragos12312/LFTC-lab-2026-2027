/* p2.txt translated to C */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    long long *data;
    long long size;
} Squad;

static void runtime_error(const char *msg) {
    fprintf(stderr, "runtime error: %s\n", msg);
    exit(1);
}

/* GANG ... SCATTER */
static Squad squad_make(long long size, const long long *values) {
    Squad s;
    s.size = size;
    s.data = malloc((size > 0 ? size : 1) * sizeof(long long));
    if (s.data == NULL) runtime_error("out of memory");
    if (size > 0) memcpy(s.data, values, size * sizeof(long long));
    return s;
}

/* squad AT index */
static long long *squad_at(Squad *s, long long index) {
    if (index < 0 || index >= s->size) runtime_error("index out of range");
    return &s->data[index];
}

static long long dsl_div(long long a, long long b) {
    if (b == 0) runtime_error("division by zero");
    return a / b;
}

static long long dsl_mod(long long a, long long b) {
    if (b == 0) runtime_error("division by zero");
    return a % b;
}

/* + - * wrap around on overflow (64 bit two's complement), as the language says */
static long long dsl_add(long long a, long long b) { return (long long)((unsigned long long)a + (unsigned long long)b); }
static long long dsl_sub(long long a, long long b) { return (long long)((unsigned long long)a - (unsigned long long)b); }
static long long dsl_mul(long long a, long long b) { return (long long)((unsigned long long)a * (unsigned long long)b); }

static long long dsl_gcd_op(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

static long long dsl_lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    long long l = dsl_mul(a / dsl_gcd_op(a, b), b);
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

static long long dsl_stats(long long x, long long y) {
    return dsl_add(dsl_pow(x, y), dsl_pow(y, x));
}

static long long read_number(void) {
    long long v;
    if (scanf("%lld", &v) != 1) runtime_error("expected a number");
    return v;
}

/* CREATE gcd FROM a AND b TOO (the program's own gcd, written with BONUS) */
long long gcd(long long a, long long b) {
    long long r = 0;
    while (b != 0) {
        r = dsl_mod(a, b);
        a = b;
        b = r;
    }
    return a;
}

/* CREATE report FROM x AND y TOO */
void report(long long x, long long y) {
    printf("GCD: %lld\n", gcd(x, y));
    printf("LCM: %lld\n", dsl_lcm(x, y));
    printf("Power sum: %lld\n", dsl_stats(x, y));
}

int main(void) {
    Squad nums = {NULL, 0};
    long long i = 0;
    long long count = 0;
    long long total = 0;
    long long g = 0;

    nums = squad_make(5, (long long[]){0, 0, 0, 0, 0});
    count = 5;
    i = 0;
    while (i < count) {
        *squad_at(&nums, i) = read_number();
        i = dsl_add(i, 1);
    }

    total = 0;
    g = *squad_at(&nums, 0);
    i = 0;
    while (i < count) {
        total = dsl_add(total, *squad_at(&nums, i));
        g = gcd(g, *squad_at(&nums, i));
        if (dsl_mod(*squad_at(&nums, i), 2) == 0) {
            printf("%lld is even\n", *squad_at(&nums, i));
        } else {
            printf("%lld is odd\n", *squad_at(&nums, i));
        }
        i = dsl_add(i, 1);
    }

    printf("Sum: %lld\n", total);
    printf("Average: %lld\n", dsl_div(total, count));
    printf("Sum times 2 minus first: %lld\n", dsl_sub(dsl_mul(total, 2), *squad_at(&nums, 0)));
    printf("GCD of all numbers: %lld\n", g);

    if (g == 1) {
        printf("The numbers are coprime\n");
    }

    report(*squad_at(&nums, 0), *squad_at(&nums, 1));

    free(nums.data);
    return 0;
}
