#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

typedef struct { long long n; long long *a; } squad;
typedef struct { int k; long long n; const char *s; squad *q; } V; /* k: 0 number, 1 string, 2 squad */

static inline void rt_err(const char *msg) { fflush(stdout); fprintf(stderr, "runtime error: %s\n", msg); exit(1); }
static inline V num(long long n) { V v = {0, n, NULL, NULL}; return v; }
static inline V str(const char *s) { V v = {1, 0, s, NULL}; return v; }
static inline long long N(V v) { if (v.k != 0) rt_err("expected a number"); return v.n; }
static inline squad *Q(V v) { if (v.k != 2) rt_err("expected a squad"); return v.q; }

static inline V add(V a, V b) { return num((long long)((unsigned long long)N(a) + (unsigned long long)N(b))); }
static inline V sub(V a, V b) { return num((long long)((unsigned long long)N(a) - (unsigned long long)N(b))); }
static inline V mul(V a, V b) { return num((long long)((unsigned long long)N(a) * (unsigned long long)N(b))); }
static inline V dv(V a, V b) { if (N(b) == 0) rt_err("division by zero"); return num(N(a) / N(b)); }
static inline V md(V a, V b) { if (N(b) == 0) rt_err("division by zero"); return num(N(a) % N(b)); }

static inline long long gcd_ll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) { long long r = a % b; a = b; b = r; }
    return a;
}
static inline long long pow_ll(long long b, long long e) {
    unsigned long long r = 1, x = (unsigned long long)b;
    if (e < 0) return 0;
    while (e > 0) { if (e & 1) r *= x; x *= x; e >>= 1; }
    return (long long)r;
}
static inline V gcd_(V a, V b) { return num(gcd_ll(N(a), N(b))); }
static inline V lcm_(V a, V b) {
    long long x = N(a), y = N(b), l;
    if (x == 0 || y == 0) return num(0);
    l = (long long)((unsigned long long)(x / gcd_ll(x, y)) * (unsigned long long)y);
    return num(l < 0 ? -l : l);
}
static inline V pw(V a, V b) { return num((long long)((unsigned long long)pow_ll(N(a), N(b)) + (unsigned long long)pow_ll(N(b), N(a)))); }

static inline V gang(int count, ...) {
    va_list ap;
    int i;
    V v = {2, 0, NULL, NULL};
    v.q = malloc(sizeof(squad));
    v.q->n = count;
    v.q->a = malloc((count > 0 ? count : 1) * sizeof(long long));
    if (v.q == NULL || v.q->a == NULL) rt_err("out of memory");
    va_start(ap, count);
    for (i = 0; i < count; i++) v.q->a[i] = N(va_arg(ap, V));
    va_end(ap);
    return v;
}
static inline long long idx(squad *q, V i) { if (N(i) < 0 || N(i) >= q->n) rt_err("index out of range"); return N(i); }
static inline V at(V s, V i) { squad *q = Q(s); return num(q->a[idx(q, i)]); }
static inline void set_at(V s, V i, V x) { squad *q = Q(s); q->a[idx(q, i)] = N(x); }

static inline V input(void) { long long x; if (scanf("%lld", &x) != 1) rt_err("expected a number"); return num(x); }
static inline void out(V v) {
    long long i;
    if (v.k == 0) printf("%lld", v.n);
    else if (v.k == 1) printf("%s", v.s);
    else {
        printf("[");
        for (i = 0; i < v.q->n; i++) printf(i ? " %lld" : "%lld", v.q->a[i]);
        printf("]");
    }
}
static inline void grades(int count, ...) {
    va_list ap;
    int i;
    va_start(ap, count);
    for (i = 0; i < count; i++) { if (i) printf(" "); out(va_arg(ap, V)); }
    va_end(ap);
    printf("\n");
}

static V v_a;
static V v_b;
static V v_neg;
static V v_unset;
static V v_sq;

static V f_fib(V v_n);
static V f_sign_name(V v_x);
static V f_show_all(V v_s, V v_len);
static V f_hello(void);

static V f_fib(V v_n) {
    if (N(v_n) < N(num(2LL))) {
        return v_n;
    }
    return add(f_fib(sub(v_n, num(1LL))), f_fib(sub(v_n, num(2LL))));
    return num(0);
}

static V f_sign_name(V v_x) {
    if (N(v_x) > N(num(0LL))) {
        return str("positive");
    }
    if (N(v_x) < N(num(0LL))) {
        return str("negative");
    }
    return str("zero");
    return num(0);
}

static V f_show_all(V v_s, V v_len) {
    V v_k = num(0);
    v_k = num(0LL);
    while (N(v_k) < N(v_len)) {
        grades(3, str("item"), v_k, at(v_s, v_k));
        v_k = add(v_k, num(1LL));
    }
    return num(0);
}

static V f_hello(void) {
    grades(1, str("hello from a function with no parameters"));
    return num(0);
}

int main(void) {
    v_a = num(0);
    v_b = num(0);
    v_neg = num(0);
    v_unset = num(0);
    v_sq = gang(0);
    v_a = input();
    v_b = input();
    v_neg = sub(num(0LL), v_a);
    f_hello();
    grades(3, str("a and b:"), v_a, v_b);
    grades(2, str("unset number:"), v_unset);
    grades(4, str("gcd lcm power sum:"), gcd_(v_a, v_b), lcm_(v_a, v_b), pw(v_a, v_b));
    grades(4, str("precedence:"), add(v_a, mul(v_b, num(2LL))), mul(add(v_a, v_b), num(2LL)), add(v_a, gcd_(num(12LL), num(18LL))));
    grades(4, str("left to right:"), sub(sub(v_a, v_b), num(1LL)), dv(dv(num(100LL), v_a), num(2LL)), pw(pw(num(2LL), num(1LL)), num(2LL)));
    grades(5, str("div and mod:"), dv(v_a, v_b), md(v_a, v_b), dv(v_neg, v_b), md(v_neg, v_b));
    grades(4, str("negative gcd and lcm:"), gcd_(v_neg, v_b), lcm_(v_neg, v_b), gcd_(v_b, v_neg));
    grades(3, str("negative power sum:"), pw(v_neg, num(3LL)), pw(num(2LL), v_neg));
    grades(3, str("mixed:"), mul(num(7LL), gcd_(num(6LL), num(4LL))), add(md(mul(v_a, v_b), num(7LL)), num(1LL)));
    if (N(v_a) >= N(v_b)) {
        grades(1, str("a is at least b"));
    } else {
        grades(1, str("a is less than b"));
    }
    if (N(v_a) <= N(v_b)) {
        grades(1, str("a is at most b"));
    }
    if (N(v_a) != N(v_b)) {
        grades(1, str("a and b are different"));
    } else {
        grades(1, str("a and b are the same"));
    }
    grades(4, str("signs:"), f_sign_name(v_a), f_sign_name(v_neg), f_sign_name(num(0LL)));
    grades(2, str("fib of a:"), f_fib(v_a));
    v_sq = gang(4, v_a, v_b, mul(v_a, v_b), f_fib(num(10LL)));
    set_at(v_sq, num(1LL), add(at(v_sq, num(1LL)), num(100LL)));
    set_at(v_sq, num(2LL), input());
    f_show_all(v_sq, num(4LL));
    grades(2, str("index by expression:"), at(v_sq, md(v_a, num(4LL))));
    grades(2, str("empty string next:"), str(""));
    return 0;
}
