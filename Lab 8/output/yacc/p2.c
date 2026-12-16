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

static V v_nums;
static V v_i;
static V v_count;
static V v_total;
static V v_g;

static V f_gcd(V v_a, V v_b);
static V f_report(V v_x, V v_y);

static V f_gcd(V v_a, V v_b) {
    V v_r = num(0);
    while (N(v_b) != N(num(0LL))) {
        v_r = md(v_a, v_b);
        v_a = v_b;
        v_b = v_r;
    }
    return v_a;
    return num(0);
}

static V f_report(V v_x, V v_y) {
    grades(2, str("GCD:"), f_gcd(v_x, v_y));
    grades(2, str("LCM:"), lcm_(v_x, v_y));
    grades(2, str("Power sum:"), pw(v_x, v_y));
    return num(0);
}

int main(void) {
    v_nums = gang(0);
    v_i = num(0);
    v_count = num(0);
    v_total = num(0);
    v_g = num(0);
    v_nums = gang(5, num(0LL), num(0LL), num(0LL), num(0LL), num(0LL));
    v_count = num(5LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_count)) {
        set_at(v_nums, v_i, input());
        v_i = add(v_i, num(1LL));
    }
    v_total = num(0LL);
    v_g = at(v_nums, num(0LL));
    v_i = num(0LL);
    while (N(v_i) < N(v_count)) {
        v_total = add(v_total, at(v_nums, v_i));
        v_g = f_gcd(v_g, at(v_nums, v_i));
        if (N(md(at(v_nums, v_i), num(2LL))) == N(num(0LL))) {
            grades(2, at(v_nums, v_i), str("is even"));
        } else {
            grades(2, at(v_nums, v_i), str("is odd"));
        }
        v_i = add(v_i, num(1LL));
    }
    grades(2, str("Sum:"), v_total);
    grades(2, str("Average:"), dv(v_total, v_count));
    grades(2, str("Sum times 2 minus first:"), sub(mul(v_total, num(2LL)), at(v_nums, num(0LL))));
    grades(2, str("GCD of all numbers:"), v_g);
    if (N(v_g) == N(num(1LL))) {
        grades(1, str("The numbers are coprime"));
    }
    f_report(at(v_nums, num(0LL)), at(v_nums, num(1LL)));
    return 0;
}
