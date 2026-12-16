/* t_ops.txt translated to C */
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

/* CREATE fib FROM n TOO */
long long fib(long long n) {
    if (n < 2) {
        return n;
    }
    return dsl_add(fib(dsl_sub(n, 1)), fib(dsl_sub(n, 2)));
}

/* CREATE sign_name FROM x TOO */
const char *sign_name(long long x) {
    if (x > 0) {
        return "positive";
    }
    if (x < 0) {
        return "negative";
    }
    return "zero";
}

/* CREATE show_all FROM s AND len TOO */
void show_all(Squad s, long long len) {
    long long k = 0;
    k = 0;
    while (k < len) {
        printf("item %lld %lld\n", k, *squad_at(&s, k));
        k = dsl_add(k, 1);
    }
}

/* CREATE hello FROM TOO */
void hello(void) {
    printf("hello from a function with no parameters\n");
}

int main(void) {
    long long a = 0;
    long long b = 0;
    long long neg = 0;
    long long unset = 0;
    Squad sq = {NULL, 0};

    a = read_number();
    b = read_number();
    neg = dsl_sub(0, a);

    hello();
    printf("a and b: %lld %lld\n", a, b);
    printf("unset number: %lld\n", unset);
    printf("gcd lcm power sum: %lld %lld %lld\n", dsl_gcd_op(a, b), dsl_lcm(a, b), dsl_stats(a, b));
    printf("precedence: %lld %lld %lld\n", dsl_add(a, dsl_mul(b, 2)), dsl_mul(dsl_add(a, b), 2), dsl_add(a, dsl_gcd_op(12, 18)));
    printf("left to right: %lld %lld %lld\n", dsl_sub(dsl_sub(a, b), 1), dsl_div(dsl_div(100, a), 2), dsl_stats(dsl_stats(2, 1), 2));
    printf("div and mod: %lld %lld %lld %lld\n", dsl_div(a, b), dsl_mod(a, b), dsl_div(neg, b), dsl_mod(neg, b));
    printf("negative gcd and lcm: %lld %lld %lld\n", dsl_gcd_op(neg, b), dsl_lcm(neg, b), dsl_gcd_op(b, neg));
    printf("negative power sum: %lld %lld\n", dsl_stats(neg, 3), dsl_stats(2, neg));
    printf("mixed: %lld %lld\n", dsl_mul(7, dsl_gcd_op(6, 4)), dsl_add(dsl_mod(dsl_mul(a, b), 7), 1));

    if (a >= b) {
        printf("a is at least b\n");
    } else {
        printf("a is less than b\n");
    }
    if (a <= b) {
        printf("a is at most b\n");
    }
    if (a != b) {
        printf("a and b are different\n");
    } else {
        printf("a and b are the same\n");
    }

    printf("signs: %s %s %s\n", sign_name(a), sign_name(neg), sign_name(0));
    printf("fib of a: %lld\n", fib(a));

    sq = squad_make(4, (long long[]){a, b, dsl_mul(a, b), fib(10)});
    *squad_at(&sq, 1) = dsl_add(*squad_at(&sq, 1), 100);
    *squad_at(&sq, 2) = read_number();
    show_all(sq, 4);
    printf("index by expression: %lld\n", *squad_at(&sq, dsl_mod(a, 4)));
    printf("empty string next: %s\n", "");

    free(sq.data);
    return 0;
}
