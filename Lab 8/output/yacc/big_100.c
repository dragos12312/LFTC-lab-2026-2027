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

static V v_rounds;
static V v_total;
static V v_res_1;
static V v_res_2;
static V v_res_3;
static V v_res_4;
static V v_res_5;
static V v_res_6;
static V v_res_7;
static V v_res_8;
static V v_res_9;
static V v_res_10;
static V v_res_11;
static V v_res_12;
static V v_res_13;
static V v_res_14;
static V v_res_15;
static V v_res_16;
static V v_res_17;
static V v_res_18;
static V v_res_19;
static V v_res_20;
static V v_res_21;
static V v_res_22;
static V v_res_23;
static V v_res_24;
static V v_res_25;
static V v_res_26;
static V v_res_27;
static V v_res_28;
static V v_res_29;
static V v_res_30;
static V v_res_31;
static V v_res_32;
static V v_res_33;
static V v_res_34;
static V v_res_35;
static V v_res_36;
static V v_res_37;
static V v_res_38;
static V v_res_39;
static V v_res_40;
static V v_res_41;
static V v_res_42;
static V v_res_43;
static V v_res_44;
static V v_res_45;
static V v_res_46;
static V v_res_47;
static V v_res_48;
static V v_res_49;
static V v_res_50;
static V v_res_51;
static V v_res_52;
static V v_res_53;
static V v_res_54;
static V v_res_55;
static V v_res_56;
static V v_res_57;
static V v_res_58;
static V v_res_59;
static V v_res_60;
static V v_res_61;
static V v_res_62;
static V v_res_63;
static V v_res_64;
static V v_res_65;
static V v_res_66;
static V v_res_67;
static V v_res_68;
static V v_res_69;
static V v_res_70;
static V v_res_71;
static V v_res_72;
static V v_res_73;
static V v_res_74;
static V v_res_75;
static V v_res_76;
static V v_res_77;
static V v_res_78;
static V v_res_79;
static V v_res_80;
static V v_res_81;
static V v_res_82;
static V v_res_83;
static V v_res_84;
static V v_res_85;
static V v_res_86;
static V v_res_87;
static V v_res_88;
static V v_res_89;
static V v_res_90;
static V v_res_91;
static V v_res_92;
static V v_res_93;
static V v_res_94;
static V v_res_95;
static V v_res_96;
static V v_res_97;
static V v_res_98;
static V v_res_99;
static V v_res_100;

static V f_work_1(V v_a, V v_n);
static V f_work_2(V v_a, V v_n);
static V f_work_3(V v_a, V v_n);
static V f_work_4(V v_a, V v_n);
static V f_work_5(V v_a, V v_n);
static V f_work_6(V v_a, V v_n);
static V f_work_7(V v_a, V v_n);
static V f_work_8(V v_a, V v_n);
static V f_work_9(V v_a, V v_n);
static V f_work_10(V v_a, V v_n);
static V f_work_11(V v_a, V v_n);
static V f_work_12(V v_a, V v_n);
static V f_work_13(V v_a, V v_n);
static V f_work_14(V v_a, V v_n);
static V f_work_15(V v_a, V v_n);
static V f_work_16(V v_a, V v_n);
static V f_work_17(V v_a, V v_n);
static V f_work_18(V v_a, V v_n);
static V f_work_19(V v_a, V v_n);
static V f_work_20(V v_a, V v_n);
static V f_work_21(V v_a, V v_n);
static V f_work_22(V v_a, V v_n);
static V f_work_23(V v_a, V v_n);
static V f_work_24(V v_a, V v_n);
static V f_work_25(V v_a, V v_n);
static V f_work_26(V v_a, V v_n);
static V f_work_27(V v_a, V v_n);
static V f_work_28(V v_a, V v_n);
static V f_work_29(V v_a, V v_n);
static V f_work_30(V v_a, V v_n);
static V f_work_31(V v_a, V v_n);
static V f_work_32(V v_a, V v_n);
static V f_work_33(V v_a, V v_n);
static V f_work_34(V v_a, V v_n);
static V f_work_35(V v_a, V v_n);
static V f_work_36(V v_a, V v_n);
static V f_work_37(V v_a, V v_n);
static V f_work_38(V v_a, V v_n);
static V f_work_39(V v_a, V v_n);
static V f_work_40(V v_a, V v_n);
static V f_work_41(V v_a, V v_n);
static V f_work_42(V v_a, V v_n);
static V f_work_43(V v_a, V v_n);
static V f_work_44(V v_a, V v_n);
static V f_work_45(V v_a, V v_n);
static V f_work_46(V v_a, V v_n);
static V f_work_47(V v_a, V v_n);
static V f_work_48(V v_a, V v_n);
static V f_work_49(V v_a, V v_n);
static V f_work_50(V v_a, V v_n);
static V f_work_51(V v_a, V v_n);
static V f_work_52(V v_a, V v_n);
static V f_work_53(V v_a, V v_n);
static V f_work_54(V v_a, V v_n);
static V f_work_55(V v_a, V v_n);
static V f_work_56(V v_a, V v_n);
static V f_work_57(V v_a, V v_n);
static V f_work_58(V v_a, V v_n);
static V f_work_59(V v_a, V v_n);
static V f_work_60(V v_a, V v_n);
static V f_work_61(V v_a, V v_n);
static V f_work_62(V v_a, V v_n);
static V f_work_63(V v_a, V v_n);
static V f_work_64(V v_a, V v_n);
static V f_work_65(V v_a, V v_n);
static V f_work_66(V v_a, V v_n);
static V f_work_67(V v_a, V v_n);
static V f_work_68(V v_a, V v_n);
static V f_work_69(V v_a, V v_n);
static V f_work_70(V v_a, V v_n);
static V f_work_71(V v_a, V v_n);
static V f_work_72(V v_a, V v_n);
static V f_work_73(V v_a, V v_n);
static V f_work_74(V v_a, V v_n);
static V f_work_75(V v_a, V v_n);
static V f_work_76(V v_a, V v_n);
static V f_work_77(V v_a, V v_n);
static V f_work_78(V v_a, V v_n);
static V f_work_79(V v_a, V v_n);
static V f_work_80(V v_a, V v_n);
static V f_work_81(V v_a, V v_n);
static V f_work_82(V v_a, V v_n);
static V f_work_83(V v_a, V v_n);
static V f_work_84(V v_a, V v_n);
static V f_work_85(V v_a, V v_n);
static V f_work_86(V v_a, V v_n);
static V f_work_87(V v_a, V v_n);
static V f_work_88(V v_a, V v_n);
static V f_work_89(V v_a, V v_n);
static V f_work_90(V v_a, V v_n);
static V f_work_91(V v_a, V v_n);
static V f_work_92(V v_a, V v_n);
static V f_work_93(V v_a, V v_n);
static V f_work_94(V v_a, V v_n);
static V f_work_95(V v_a, V v_n);
static V f_work_96(V v_a, V v_n);
static V f_work_97(V v_a, V v_n);
static V f_work_98(V v_a, V v_n);
static V f_work_99(V v_a, V v_n);
static V f_work_100(V v_a, V v_n);

static V f_work_1(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(13LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100001LL))) {
            v_r = md(v_r, num(100001LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_2(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(14LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100002LL))) {
            v_r = md(v_r, num(100002LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_3(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(15LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100003LL))) {
            v_r = md(v_r, num(100003LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_4(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(16LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100004LL))) {
            v_r = md(v_r, num(100004LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_5(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(17LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100005LL))) {
            v_r = md(v_r, num(100005LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_6(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(18LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100006LL))) {
            v_r = md(v_r, num(100006LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_7(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(19LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100007LL))) {
            v_r = md(v_r, num(100007LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_8(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(20LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100008LL))) {
            v_r = md(v_r, num(100008LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_9(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(21LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100009LL))) {
            v_r = md(v_r, num(100009LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_10(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(22LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100010LL))) {
            v_r = md(v_r, num(100010LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_11(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(23LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100011LL))) {
            v_r = md(v_r, num(100011LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_12(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(24LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100012LL))) {
            v_r = md(v_r, num(100012LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_13(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(25LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100013LL))) {
            v_r = md(v_r, num(100013LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_14(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(26LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100014LL))) {
            v_r = md(v_r, num(100014LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_15(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(27LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100015LL))) {
            v_r = md(v_r, num(100015LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_16(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(28LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100016LL))) {
            v_r = md(v_r, num(100016LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_17(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(29LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100017LL))) {
            v_r = md(v_r, num(100017LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_18(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(30LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100018LL))) {
            v_r = md(v_r, num(100018LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_19(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(31LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100019LL))) {
            v_r = md(v_r, num(100019LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_20(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(32LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100020LL))) {
            v_r = md(v_r, num(100020LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_21(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(33LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100021LL))) {
            v_r = md(v_r, num(100021LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_22(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(34LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100022LL))) {
            v_r = md(v_r, num(100022LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_23(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(35LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100023LL))) {
            v_r = md(v_r, num(100023LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_24(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(36LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100024LL))) {
            v_r = md(v_r, num(100024LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_25(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(37LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100025LL))) {
            v_r = md(v_r, num(100025LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_26(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(38LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100026LL))) {
            v_r = md(v_r, num(100026LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_27(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(39LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100027LL))) {
            v_r = md(v_r, num(100027LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_28(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(40LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100028LL))) {
            v_r = md(v_r, num(100028LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_29(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(41LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100029LL))) {
            v_r = md(v_r, num(100029LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_30(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(42LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100030LL))) {
            v_r = md(v_r, num(100030LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_31(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(43LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100031LL))) {
            v_r = md(v_r, num(100031LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_32(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(44LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100032LL))) {
            v_r = md(v_r, num(100032LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_33(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(45LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100033LL))) {
            v_r = md(v_r, num(100033LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_34(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(46LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100034LL))) {
            v_r = md(v_r, num(100034LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_35(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(47LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100035LL))) {
            v_r = md(v_r, num(100035LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_36(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(48LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100036LL))) {
            v_r = md(v_r, num(100036LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_37(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(49LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100037LL))) {
            v_r = md(v_r, num(100037LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_38(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(50LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100038LL))) {
            v_r = md(v_r, num(100038LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_39(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(51LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100039LL))) {
            v_r = md(v_r, num(100039LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_40(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(52LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100040LL))) {
            v_r = md(v_r, num(100040LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_41(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(53LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100041LL))) {
            v_r = md(v_r, num(100041LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_42(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(54LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100042LL))) {
            v_r = md(v_r, num(100042LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_43(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(55LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100043LL))) {
            v_r = md(v_r, num(100043LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_44(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(56LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100044LL))) {
            v_r = md(v_r, num(100044LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_45(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(57LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100045LL))) {
            v_r = md(v_r, num(100045LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_46(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(58LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100046LL))) {
            v_r = md(v_r, num(100046LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_47(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(59LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100047LL))) {
            v_r = md(v_r, num(100047LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_48(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(60LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100048LL))) {
            v_r = md(v_r, num(100048LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_49(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(61LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100049LL))) {
            v_r = md(v_r, num(100049LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_50(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(12LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100050LL))) {
            v_r = md(v_r, num(100050LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_51(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(13LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100051LL))) {
            v_r = md(v_r, num(100051LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_52(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(14LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100052LL))) {
            v_r = md(v_r, num(100052LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_53(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(15LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100053LL))) {
            v_r = md(v_r, num(100053LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_54(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(16LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100054LL))) {
            v_r = md(v_r, num(100054LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_55(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(17LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100055LL))) {
            v_r = md(v_r, num(100055LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_56(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(18LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100056LL))) {
            v_r = md(v_r, num(100056LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_57(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(19LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100057LL))) {
            v_r = md(v_r, num(100057LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_58(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(20LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100058LL))) {
            v_r = md(v_r, num(100058LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_59(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(21LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100059LL))) {
            v_r = md(v_r, num(100059LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_60(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(22LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100060LL))) {
            v_r = md(v_r, num(100060LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_61(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(23LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100061LL))) {
            v_r = md(v_r, num(100061LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_62(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(24LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100062LL))) {
            v_r = md(v_r, num(100062LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_63(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(25LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100063LL))) {
            v_r = md(v_r, num(100063LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_64(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(26LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100064LL))) {
            v_r = md(v_r, num(100064LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_65(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(27LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100065LL))) {
            v_r = md(v_r, num(100065LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_66(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(28LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100066LL))) {
            v_r = md(v_r, num(100066LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_67(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(29LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100067LL))) {
            v_r = md(v_r, num(100067LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_68(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(30LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100068LL))) {
            v_r = md(v_r, num(100068LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_69(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(31LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100069LL))) {
            v_r = md(v_r, num(100069LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_70(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(32LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100070LL))) {
            v_r = md(v_r, num(100070LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_71(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(33LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100071LL))) {
            v_r = md(v_r, num(100071LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_72(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(34LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100072LL))) {
            v_r = md(v_r, num(100072LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_73(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(35LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100073LL))) {
            v_r = md(v_r, num(100073LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_74(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(36LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100074LL))) {
            v_r = md(v_r, num(100074LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_75(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(37LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100075LL))) {
            v_r = md(v_r, num(100075LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_76(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(38LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100076LL))) {
            v_r = md(v_r, num(100076LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_77(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(39LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100077LL))) {
            v_r = md(v_r, num(100077LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_78(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(40LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100078LL))) {
            v_r = md(v_r, num(100078LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_79(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(41LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100079LL))) {
            v_r = md(v_r, num(100079LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_80(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(42LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100080LL))) {
            v_r = md(v_r, num(100080LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_81(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(43LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100081LL))) {
            v_r = md(v_r, num(100081LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_82(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(44LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100082LL))) {
            v_r = md(v_r, num(100082LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_83(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(45LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100083LL))) {
            v_r = md(v_r, num(100083LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_84(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(46LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100084LL))) {
            v_r = md(v_r, num(100084LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_85(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(47LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100085LL))) {
            v_r = md(v_r, num(100085LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_86(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(48LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100086LL))) {
            v_r = md(v_r, num(100086LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_87(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(49LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100087LL))) {
            v_r = md(v_r, num(100087LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_88(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(50LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100088LL))) {
            v_r = md(v_r, num(100088LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_89(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(51LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100089LL))) {
            v_r = md(v_r, num(100089LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_90(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(52LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100090LL))) {
            v_r = md(v_r, num(100090LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_91(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(53LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100091LL))) {
            v_r = md(v_r, num(100091LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_92(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(54LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100092LL))) {
            v_r = md(v_r, num(100092LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_93(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(55LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100093LL))) {
            v_r = md(v_r, num(100093LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_94(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(56LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100094LL))) {
            v_r = md(v_r, num(100094LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_95(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(57LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100095LL))) {
            v_r = md(v_r, num(100095LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_96(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(58LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100096LL))) {
            v_r = md(v_r, num(100096LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_97(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(59LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100097LL))) {
            v_r = md(v_r, num(100097LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_98(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(60LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100098LL))) {
            v_r = md(v_r, num(100098LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_99(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(61LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100099LL))) {
            v_r = md(v_r, num(100099LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

static V f_work_100(V v_a, V v_n) {
    V v_r = num(0);
    V v_i = num(0);
    v_r = num(0LL);
    v_i = num(0LL);
    while (N(v_i) < N(v_n)) {
        v_r = add(v_r, mul(gcd_(add(v_a, v_i), num(12LL)), add(md(v_i, num(7LL)), num(1LL))));
        if (N(v_r) > N(num(100100LL))) {
            v_r = md(v_r, num(100100LL));
        }
        v_i = add(v_i, num(1LL));
    }
    return v_r;
    return num(0);
}

int main(void) {
    v_rounds = num(0);
    v_total = num(0);
    v_rounds = input();
    v_total = num(0LL);
    v_res_1 = num(0);
    v_res_1 = f_work_1(num(1LL), v_rounds);
    if (N(md(v_res_1, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_1);
    } else {
        v_total = sub(v_total, lcm_(v_res_1, num(3LL)));
    }
    grades(3, str("block"), num(1LL), v_res_1);
    v_res_2 = num(0);
    v_res_2 = f_work_2(num(2LL), v_rounds);
    if (N(md(v_res_2, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_2);
    } else {
        v_total = sub(v_total, lcm_(v_res_2, num(3LL)));
    }
    grades(3, str("block"), num(2LL), v_res_2);
    v_res_3 = num(0);
    v_res_3 = f_work_3(num(3LL), v_rounds);
    if (N(md(v_res_3, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_3);
    } else {
        v_total = sub(v_total, lcm_(v_res_3, num(3LL)));
    }
    grades(3, str("block"), num(3LL), v_res_3);
    v_res_4 = num(0);
    v_res_4 = f_work_4(num(4LL), v_rounds);
    if (N(md(v_res_4, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_4);
    } else {
        v_total = sub(v_total, lcm_(v_res_4, num(3LL)));
    }
    grades(3, str("block"), num(4LL), v_res_4);
    v_res_5 = num(0);
    v_res_5 = f_work_5(num(5LL), v_rounds);
    if (N(md(v_res_5, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_5);
    } else {
        v_total = sub(v_total, lcm_(v_res_5, num(3LL)));
    }
    grades(3, str("block"), num(5LL), v_res_5);
    v_res_6 = num(0);
    v_res_6 = f_work_6(num(6LL), v_rounds);
    if (N(md(v_res_6, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_6);
    } else {
        v_total = sub(v_total, lcm_(v_res_6, num(3LL)));
    }
    grades(3, str("block"), num(6LL), v_res_6);
    v_res_7 = num(0);
    v_res_7 = f_work_7(num(7LL), v_rounds);
    if (N(md(v_res_7, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_7);
    } else {
        v_total = sub(v_total, lcm_(v_res_7, num(3LL)));
    }
    grades(3, str("block"), num(7LL), v_res_7);
    v_res_8 = num(0);
    v_res_8 = f_work_8(num(8LL), v_rounds);
    if (N(md(v_res_8, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_8);
    } else {
        v_total = sub(v_total, lcm_(v_res_8, num(3LL)));
    }
    grades(3, str("block"), num(8LL), v_res_8);
    v_res_9 = num(0);
    v_res_9 = f_work_9(num(9LL), v_rounds);
    if (N(md(v_res_9, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_9);
    } else {
        v_total = sub(v_total, lcm_(v_res_9, num(3LL)));
    }
    grades(3, str("block"), num(9LL), v_res_9);
    v_res_10 = num(0);
    v_res_10 = f_work_10(num(10LL), v_rounds);
    if (N(md(v_res_10, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_10);
    } else {
        v_total = sub(v_total, lcm_(v_res_10, num(3LL)));
    }
    grades(3, str("block"), num(10LL), v_res_10);
    v_res_11 = num(0);
    v_res_11 = f_work_11(num(11LL), v_rounds);
    if (N(md(v_res_11, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_11);
    } else {
        v_total = sub(v_total, lcm_(v_res_11, num(3LL)));
    }
    grades(3, str("block"), num(11LL), v_res_11);
    v_res_12 = num(0);
    v_res_12 = f_work_12(num(12LL), v_rounds);
    if (N(md(v_res_12, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_12);
    } else {
        v_total = sub(v_total, lcm_(v_res_12, num(3LL)));
    }
    grades(3, str("block"), num(12LL), v_res_12);
    v_res_13 = num(0);
    v_res_13 = f_work_13(num(13LL), v_rounds);
    if (N(md(v_res_13, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_13);
    } else {
        v_total = sub(v_total, lcm_(v_res_13, num(3LL)));
    }
    grades(3, str("block"), num(13LL), v_res_13);
    v_res_14 = num(0);
    v_res_14 = f_work_14(num(14LL), v_rounds);
    if (N(md(v_res_14, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_14);
    } else {
        v_total = sub(v_total, lcm_(v_res_14, num(3LL)));
    }
    grades(3, str("block"), num(14LL), v_res_14);
    v_res_15 = num(0);
    v_res_15 = f_work_15(num(15LL), v_rounds);
    if (N(md(v_res_15, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_15);
    } else {
        v_total = sub(v_total, lcm_(v_res_15, num(3LL)));
    }
    grades(3, str("block"), num(15LL), v_res_15);
    v_res_16 = num(0);
    v_res_16 = f_work_16(num(16LL), v_rounds);
    if (N(md(v_res_16, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_16);
    } else {
        v_total = sub(v_total, lcm_(v_res_16, num(3LL)));
    }
    grades(3, str("block"), num(16LL), v_res_16);
    v_res_17 = num(0);
    v_res_17 = f_work_17(num(17LL), v_rounds);
    if (N(md(v_res_17, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_17);
    } else {
        v_total = sub(v_total, lcm_(v_res_17, num(3LL)));
    }
    grades(3, str("block"), num(17LL), v_res_17);
    v_res_18 = num(0);
    v_res_18 = f_work_18(num(18LL), v_rounds);
    if (N(md(v_res_18, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_18);
    } else {
        v_total = sub(v_total, lcm_(v_res_18, num(3LL)));
    }
    grades(3, str("block"), num(18LL), v_res_18);
    v_res_19 = num(0);
    v_res_19 = f_work_19(num(19LL), v_rounds);
    if (N(md(v_res_19, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_19);
    } else {
        v_total = sub(v_total, lcm_(v_res_19, num(3LL)));
    }
    grades(3, str("block"), num(19LL), v_res_19);
    v_res_20 = num(0);
    v_res_20 = f_work_20(num(20LL), v_rounds);
    if (N(md(v_res_20, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_20);
    } else {
        v_total = sub(v_total, lcm_(v_res_20, num(3LL)));
    }
    grades(3, str("block"), num(20LL), v_res_20);
    v_res_21 = num(0);
    v_res_21 = f_work_21(num(21LL), v_rounds);
    if (N(md(v_res_21, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_21);
    } else {
        v_total = sub(v_total, lcm_(v_res_21, num(3LL)));
    }
    grades(3, str("block"), num(21LL), v_res_21);
    v_res_22 = num(0);
    v_res_22 = f_work_22(num(22LL), v_rounds);
    if (N(md(v_res_22, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_22);
    } else {
        v_total = sub(v_total, lcm_(v_res_22, num(3LL)));
    }
    grades(3, str("block"), num(22LL), v_res_22);
    v_res_23 = num(0);
    v_res_23 = f_work_23(num(23LL), v_rounds);
    if (N(md(v_res_23, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_23);
    } else {
        v_total = sub(v_total, lcm_(v_res_23, num(3LL)));
    }
    grades(3, str("block"), num(23LL), v_res_23);
    v_res_24 = num(0);
    v_res_24 = f_work_24(num(24LL), v_rounds);
    if (N(md(v_res_24, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_24);
    } else {
        v_total = sub(v_total, lcm_(v_res_24, num(3LL)));
    }
    grades(3, str("block"), num(24LL), v_res_24);
    v_res_25 = num(0);
    v_res_25 = f_work_25(num(25LL), v_rounds);
    if (N(md(v_res_25, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_25);
    } else {
        v_total = sub(v_total, lcm_(v_res_25, num(3LL)));
    }
    grades(3, str("block"), num(25LL), v_res_25);
    v_res_26 = num(0);
    v_res_26 = f_work_26(num(26LL), v_rounds);
    if (N(md(v_res_26, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_26);
    } else {
        v_total = sub(v_total, lcm_(v_res_26, num(3LL)));
    }
    grades(3, str("block"), num(26LL), v_res_26);
    v_res_27 = num(0);
    v_res_27 = f_work_27(num(27LL), v_rounds);
    if (N(md(v_res_27, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_27);
    } else {
        v_total = sub(v_total, lcm_(v_res_27, num(3LL)));
    }
    grades(3, str("block"), num(27LL), v_res_27);
    v_res_28 = num(0);
    v_res_28 = f_work_28(num(28LL), v_rounds);
    if (N(md(v_res_28, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_28);
    } else {
        v_total = sub(v_total, lcm_(v_res_28, num(3LL)));
    }
    grades(3, str("block"), num(28LL), v_res_28);
    v_res_29 = num(0);
    v_res_29 = f_work_29(num(29LL), v_rounds);
    if (N(md(v_res_29, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_29);
    } else {
        v_total = sub(v_total, lcm_(v_res_29, num(3LL)));
    }
    grades(3, str("block"), num(29LL), v_res_29);
    v_res_30 = num(0);
    v_res_30 = f_work_30(num(30LL), v_rounds);
    if (N(md(v_res_30, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_30);
    } else {
        v_total = sub(v_total, lcm_(v_res_30, num(3LL)));
    }
    grades(3, str("block"), num(30LL), v_res_30);
    v_res_31 = num(0);
    v_res_31 = f_work_31(num(31LL), v_rounds);
    if (N(md(v_res_31, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_31);
    } else {
        v_total = sub(v_total, lcm_(v_res_31, num(3LL)));
    }
    grades(3, str("block"), num(31LL), v_res_31);
    v_res_32 = num(0);
    v_res_32 = f_work_32(num(32LL), v_rounds);
    if (N(md(v_res_32, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_32);
    } else {
        v_total = sub(v_total, lcm_(v_res_32, num(3LL)));
    }
    grades(3, str("block"), num(32LL), v_res_32);
    v_res_33 = num(0);
    v_res_33 = f_work_33(num(33LL), v_rounds);
    if (N(md(v_res_33, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_33);
    } else {
        v_total = sub(v_total, lcm_(v_res_33, num(3LL)));
    }
    grades(3, str("block"), num(33LL), v_res_33);
    v_res_34 = num(0);
    v_res_34 = f_work_34(num(34LL), v_rounds);
    if (N(md(v_res_34, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_34);
    } else {
        v_total = sub(v_total, lcm_(v_res_34, num(3LL)));
    }
    grades(3, str("block"), num(34LL), v_res_34);
    v_res_35 = num(0);
    v_res_35 = f_work_35(num(35LL), v_rounds);
    if (N(md(v_res_35, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_35);
    } else {
        v_total = sub(v_total, lcm_(v_res_35, num(3LL)));
    }
    grades(3, str("block"), num(35LL), v_res_35);
    v_res_36 = num(0);
    v_res_36 = f_work_36(num(36LL), v_rounds);
    if (N(md(v_res_36, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_36);
    } else {
        v_total = sub(v_total, lcm_(v_res_36, num(3LL)));
    }
    grades(3, str("block"), num(36LL), v_res_36);
    v_res_37 = num(0);
    v_res_37 = f_work_37(num(37LL), v_rounds);
    if (N(md(v_res_37, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_37);
    } else {
        v_total = sub(v_total, lcm_(v_res_37, num(3LL)));
    }
    grades(3, str("block"), num(37LL), v_res_37);
    v_res_38 = num(0);
    v_res_38 = f_work_38(num(38LL), v_rounds);
    if (N(md(v_res_38, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_38);
    } else {
        v_total = sub(v_total, lcm_(v_res_38, num(3LL)));
    }
    grades(3, str("block"), num(38LL), v_res_38);
    v_res_39 = num(0);
    v_res_39 = f_work_39(num(39LL), v_rounds);
    if (N(md(v_res_39, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_39);
    } else {
        v_total = sub(v_total, lcm_(v_res_39, num(3LL)));
    }
    grades(3, str("block"), num(39LL), v_res_39);
    v_res_40 = num(0);
    v_res_40 = f_work_40(num(40LL), v_rounds);
    if (N(md(v_res_40, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_40);
    } else {
        v_total = sub(v_total, lcm_(v_res_40, num(3LL)));
    }
    grades(3, str("block"), num(40LL), v_res_40);
    v_res_41 = num(0);
    v_res_41 = f_work_41(num(41LL), v_rounds);
    if (N(md(v_res_41, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_41);
    } else {
        v_total = sub(v_total, lcm_(v_res_41, num(3LL)));
    }
    grades(3, str("block"), num(41LL), v_res_41);
    v_res_42 = num(0);
    v_res_42 = f_work_42(num(42LL), v_rounds);
    if (N(md(v_res_42, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_42);
    } else {
        v_total = sub(v_total, lcm_(v_res_42, num(3LL)));
    }
    grades(3, str("block"), num(42LL), v_res_42);
    v_res_43 = num(0);
    v_res_43 = f_work_43(num(43LL), v_rounds);
    if (N(md(v_res_43, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_43);
    } else {
        v_total = sub(v_total, lcm_(v_res_43, num(3LL)));
    }
    grades(3, str("block"), num(43LL), v_res_43);
    v_res_44 = num(0);
    v_res_44 = f_work_44(num(44LL), v_rounds);
    if (N(md(v_res_44, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_44);
    } else {
        v_total = sub(v_total, lcm_(v_res_44, num(3LL)));
    }
    grades(3, str("block"), num(44LL), v_res_44);
    v_res_45 = num(0);
    v_res_45 = f_work_45(num(45LL), v_rounds);
    if (N(md(v_res_45, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_45);
    } else {
        v_total = sub(v_total, lcm_(v_res_45, num(3LL)));
    }
    grades(3, str("block"), num(45LL), v_res_45);
    v_res_46 = num(0);
    v_res_46 = f_work_46(num(46LL), v_rounds);
    if (N(md(v_res_46, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_46);
    } else {
        v_total = sub(v_total, lcm_(v_res_46, num(3LL)));
    }
    grades(3, str("block"), num(46LL), v_res_46);
    v_res_47 = num(0);
    v_res_47 = f_work_47(num(47LL), v_rounds);
    if (N(md(v_res_47, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_47);
    } else {
        v_total = sub(v_total, lcm_(v_res_47, num(3LL)));
    }
    grades(3, str("block"), num(47LL), v_res_47);
    v_res_48 = num(0);
    v_res_48 = f_work_48(num(48LL), v_rounds);
    if (N(md(v_res_48, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_48);
    } else {
        v_total = sub(v_total, lcm_(v_res_48, num(3LL)));
    }
    grades(3, str("block"), num(48LL), v_res_48);
    v_res_49 = num(0);
    v_res_49 = f_work_49(num(49LL), v_rounds);
    if (N(md(v_res_49, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_49);
    } else {
        v_total = sub(v_total, lcm_(v_res_49, num(3LL)));
    }
    grades(3, str("block"), num(49LL), v_res_49);
    v_res_50 = num(0);
    v_res_50 = f_work_50(num(50LL), v_rounds);
    if (N(md(v_res_50, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_50);
    } else {
        v_total = sub(v_total, lcm_(v_res_50, num(3LL)));
    }
    grades(3, str("block"), num(50LL), v_res_50);
    v_res_51 = num(0);
    v_res_51 = f_work_51(num(51LL), v_rounds);
    if (N(md(v_res_51, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_51);
    } else {
        v_total = sub(v_total, lcm_(v_res_51, num(3LL)));
    }
    grades(3, str("block"), num(51LL), v_res_51);
    v_res_52 = num(0);
    v_res_52 = f_work_52(num(52LL), v_rounds);
    if (N(md(v_res_52, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_52);
    } else {
        v_total = sub(v_total, lcm_(v_res_52, num(3LL)));
    }
    grades(3, str("block"), num(52LL), v_res_52);
    v_res_53 = num(0);
    v_res_53 = f_work_53(num(53LL), v_rounds);
    if (N(md(v_res_53, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_53);
    } else {
        v_total = sub(v_total, lcm_(v_res_53, num(3LL)));
    }
    grades(3, str("block"), num(53LL), v_res_53);
    v_res_54 = num(0);
    v_res_54 = f_work_54(num(54LL), v_rounds);
    if (N(md(v_res_54, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_54);
    } else {
        v_total = sub(v_total, lcm_(v_res_54, num(3LL)));
    }
    grades(3, str("block"), num(54LL), v_res_54);
    v_res_55 = num(0);
    v_res_55 = f_work_55(num(55LL), v_rounds);
    if (N(md(v_res_55, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_55);
    } else {
        v_total = sub(v_total, lcm_(v_res_55, num(3LL)));
    }
    grades(3, str("block"), num(55LL), v_res_55);
    v_res_56 = num(0);
    v_res_56 = f_work_56(num(56LL), v_rounds);
    if (N(md(v_res_56, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_56);
    } else {
        v_total = sub(v_total, lcm_(v_res_56, num(3LL)));
    }
    grades(3, str("block"), num(56LL), v_res_56);
    v_res_57 = num(0);
    v_res_57 = f_work_57(num(57LL), v_rounds);
    if (N(md(v_res_57, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_57);
    } else {
        v_total = sub(v_total, lcm_(v_res_57, num(3LL)));
    }
    grades(3, str("block"), num(57LL), v_res_57);
    v_res_58 = num(0);
    v_res_58 = f_work_58(num(58LL), v_rounds);
    if (N(md(v_res_58, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_58);
    } else {
        v_total = sub(v_total, lcm_(v_res_58, num(3LL)));
    }
    grades(3, str("block"), num(58LL), v_res_58);
    v_res_59 = num(0);
    v_res_59 = f_work_59(num(59LL), v_rounds);
    if (N(md(v_res_59, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_59);
    } else {
        v_total = sub(v_total, lcm_(v_res_59, num(3LL)));
    }
    grades(3, str("block"), num(59LL), v_res_59);
    v_res_60 = num(0);
    v_res_60 = f_work_60(num(60LL), v_rounds);
    if (N(md(v_res_60, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_60);
    } else {
        v_total = sub(v_total, lcm_(v_res_60, num(3LL)));
    }
    grades(3, str("block"), num(60LL), v_res_60);
    v_res_61 = num(0);
    v_res_61 = f_work_61(num(61LL), v_rounds);
    if (N(md(v_res_61, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_61);
    } else {
        v_total = sub(v_total, lcm_(v_res_61, num(3LL)));
    }
    grades(3, str("block"), num(61LL), v_res_61);
    v_res_62 = num(0);
    v_res_62 = f_work_62(num(62LL), v_rounds);
    if (N(md(v_res_62, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_62);
    } else {
        v_total = sub(v_total, lcm_(v_res_62, num(3LL)));
    }
    grades(3, str("block"), num(62LL), v_res_62);
    v_res_63 = num(0);
    v_res_63 = f_work_63(num(63LL), v_rounds);
    if (N(md(v_res_63, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_63);
    } else {
        v_total = sub(v_total, lcm_(v_res_63, num(3LL)));
    }
    grades(3, str("block"), num(63LL), v_res_63);
    v_res_64 = num(0);
    v_res_64 = f_work_64(num(64LL), v_rounds);
    if (N(md(v_res_64, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_64);
    } else {
        v_total = sub(v_total, lcm_(v_res_64, num(3LL)));
    }
    grades(3, str("block"), num(64LL), v_res_64);
    v_res_65 = num(0);
    v_res_65 = f_work_65(num(65LL), v_rounds);
    if (N(md(v_res_65, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_65);
    } else {
        v_total = sub(v_total, lcm_(v_res_65, num(3LL)));
    }
    grades(3, str("block"), num(65LL), v_res_65);
    v_res_66 = num(0);
    v_res_66 = f_work_66(num(66LL), v_rounds);
    if (N(md(v_res_66, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_66);
    } else {
        v_total = sub(v_total, lcm_(v_res_66, num(3LL)));
    }
    grades(3, str("block"), num(66LL), v_res_66);
    v_res_67 = num(0);
    v_res_67 = f_work_67(num(67LL), v_rounds);
    if (N(md(v_res_67, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_67);
    } else {
        v_total = sub(v_total, lcm_(v_res_67, num(3LL)));
    }
    grades(3, str("block"), num(67LL), v_res_67);
    v_res_68 = num(0);
    v_res_68 = f_work_68(num(68LL), v_rounds);
    if (N(md(v_res_68, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_68);
    } else {
        v_total = sub(v_total, lcm_(v_res_68, num(3LL)));
    }
    grades(3, str("block"), num(68LL), v_res_68);
    v_res_69 = num(0);
    v_res_69 = f_work_69(num(69LL), v_rounds);
    if (N(md(v_res_69, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_69);
    } else {
        v_total = sub(v_total, lcm_(v_res_69, num(3LL)));
    }
    grades(3, str("block"), num(69LL), v_res_69);
    v_res_70 = num(0);
    v_res_70 = f_work_70(num(70LL), v_rounds);
    if (N(md(v_res_70, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_70);
    } else {
        v_total = sub(v_total, lcm_(v_res_70, num(3LL)));
    }
    grades(3, str("block"), num(70LL), v_res_70);
    v_res_71 = num(0);
    v_res_71 = f_work_71(num(71LL), v_rounds);
    if (N(md(v_res_71, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_71);
    } else {
        v_total = sub(v_total, lcm_(v_res_71, num(3LL)));
    }
    grades(3, str("block"), num(71LL), v_res_71);
    v_res_72 = num(0);
    v_res_72 = f_work_72(num(72LL), v_rounds);
    if (N(md(v_res_72, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_72);
    } else {
        v_total = sub(v_total, lcm_(v_res_72, num(3LL)));
    }
    grades(3, str("block"), num(72LL), v_res_72);
    v_res_73 = num(0);
    v_res_73 = f_work_73(num(73LL), v_rounds);
    if (N(md(v_res_73, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_73);
    } else {
        v_total = sub(v_total, lcm_(v_res_73, num(3LL)));
    }
    grades(3, str("block"), num(73LL), v_res_73);
    v_res_74 = num(0);
    v_res_74 = f_work_74(num(74LL), v_rounds);
    if (N(md(v_res_74, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_74);
    } else {
        v_total = sub(v_total, lcm_(v_res_74, num(3LL)));
    }
    grades(3, str("block"), num(74LL), v_res_74);
    v_res_75 = num(0);
    v_res_75 = f_work_75(num(75LL), v_rounds);
    if (N(md(v_res_75, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_75);
    } else {
        v_total = sub(v_total, lcm_(v_res_75, num(3LL)));
    }
    grades(3, str("block"), num(75LL), v_res_75);
    v_res_76 = num(0);
    v_res_76 = f_work_76(num(76LL), v_rounds);
    if (N(md(v_res_76, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_76);
    } else {
        v_total = sub(v_total, lcm_(v_res_76, num(3LL)));
    }
    grades(3, str("block"), num(76LL), v_res_76);
    v_res_77 = num(0);
    v_res_77 = f_work_77(num(77LL), v_rounds);
    if (N(md(v_res_77, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_77);
    } else {
        v_total = sub(v_total, lcm_(v_res_77, num(3LL)));
    }
    grades(3, str("block"), num(77LL), v_res_77);
    v_res_78 = num(0);
    v_res_78 = f_work_78(num(78LL), v_rounds);
    if (N(md(v_res_78, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_78);
    } else {
        v_total = sub(v_total, lcm_(v_res_78, num(3LL)));
    }
    grades(3, str("block"), num(78LL), v_res_78);
    v_res_79 = num(0);
    v_res_79 = f_work_79(num(79LL), v_rounds);
    if (N(md(v_res_79, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_79);
    } else {
        v_total = sub(v_total, lcm_(v_res_79, num(3LL)));
    }
    grades(3, str("block"), num(79LL), v_res_79);
    v_res_80 = num(0);
    v_res_80 = f_work_80(num(80LL), v_rounds);
    if (N(md(v_res_80, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_80);
    } else {
        v_total = sub(v_total, lcm_(v_res_80, num(3LL)));
    }
    grades(3, str("block"), num(80LL), v_res_80);
    v_res_81 = num(0);
    v_res_81 = f_work_81(num(81LL), v_rounds);
    if (N(md(v_res_81, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_81);
    } else {
        v_total = sub(v_total, lcm_(v_res_81, num(3LL)));
    }
    grades(3, str("block"), num(81LL), v_res_81);
    v_res_82 = num(0);
    v_res_82 = f_work_82(num(82LL), v_rounds);
    if (N(md(v_res_82, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_82);
    } else {
        v_total = sub(v_total, lcm_(v_res_82, num(3LL)));
    }
    grades(3, str("block"), num(82LL), v_res_82);
    v_res_83 = num(0);
    v_res_83 = f_work_83(num(83LL), v_rounds);
    if (N(md(v_res_83, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_83);
    } else {
        v_total = sub(v_total, lcm_(v_res_83, num(3LL)));
    }
    grades(3, str("block"), num(83LL), v_res_83);
    v_res_84 = num(0);
    v_res_84 = f_work_84(num(84LL), v_rounds);
    if (N(md(v_res_84, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_84);
    } else {
        v_total = sub(v_total, lcm_(v_res_84, num(3LL)));
    }
    grades(3, str("block"), num(84LL), v_res_84);
    v_res_85 = num(0);
    v_res_85 = f_work_85(num(85LL), v_rounds);
    if (N(md(v_res_85, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_85);
    } else {
        v_total = sub(v_total, lcm_(v_res_85, num(3LL)));
    }
    grades(3, str("block"), num(85LL), v_res_85);
    v_res_86 = num(0);
    v_res_86 = f_work_86(num(86LL), v_rounds);
    if (N(md(v_res_86, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_86);
    } else {
        v_total = sub(v_total, lcm_(v_res_86, num(3LL)));
    }
    grades(3, str("block"), num(86LL), v_res_86);
    v_res_87 = num(0);
    v_res_87 = f_work_87(num(87LL), v_rounds);
    if (N(md(v_res_87, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_87);
    } else {
        v_total = sub(v_total, lcm_(v_res_87, num(3LL)));
    }
    grades(3, str("block"), num(87LL), v_res_87);
    v_res_88 = num(0);
    v_res_88 = f_work_88(num(88LL), v_rounds);
    if (N(md(v_res_88, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_88);
    } else {
        v_total = sub(v_total, lcm_(v_res_88, num(3LL)));
    }
    grades(3, str("block"), num(88LL), v_res_88);
    v_res_89 = num(0);
    v_res_89 = f_work_89(num(89LL), v_rounds);
    if (N(md(v_res_89, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_89);
    } else {
        v_total = sub(v_total, lcm_(v_res_89, num(3LL)));
    }
    grades(3, str("block"), num(89LL), v_res_89);
    v_res_90 = num(0);
    v_res_90 = f_work_90(num(90LL), v_rounds);
    if (N(md(v_res_90, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_90);
    } else {
        v_total = sub(v_total, lcm_(v_res_90, num(3LL)));
    }
    grades(3, str("block"), num(90LL), v_res_90);
    v_res_91 = num(0);
    v_res_91 = f_work_91(num(91LL), v_rounds);
    if (N(md(v_res_91, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_91);
    } else {
        v_total = sub(v_total, lcm_(v_res_91, num(3LL)));
    }
    grades(3, str("block"), num(91LL), v_res_91);
    v_res_92 = num(0);
    v_res_92 = f_work_92(num(92LL), v_rounds);
    if (N(md(v_res_92, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_92);
    } else {
        v_total = sub(v_total, lcm_(v_res_92, num(3LL)));
    }
    grades(3, str("block"), num(92LL), v_res_92);
    v_res_93 = num(0);
    v_res_93 = f_work_93(num(93LL), v_rounds);
    if (N(md(v_res_93, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_93);
    } else {
        v_total = sub(v_total, lcm_(v_res_93, num(3LL)));
    }
    grades(3, str("block"), num(93LL), v_res_93);
    v_res_94 = num(0);
    v_res_94 = f_work_94(num(94LL), v_rounds);
    if (N(md(v_res_94, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_94);
    } else {
        v_total = sub(v_total, lcm_(v_res_94, num(3LL)));
    }
    grades(3, str("block"), num(94LL), v_res_94);
    v_res_95 = num(0);
    v_res_95 = f_work_95(num(95LL), v_rounds);
    if (N(md(v_res_95, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_95);
    } else {
        v_total = sub(v_total, lcm_(v_res_95, num(3LL)));
    }
    grades(3, str("block"), num(95LL), v_res_95);
    v_res_96 = num(0);
    v_res_96 = f_work_96(num(96LL), v_rounds);
    if (N(md(v_res_96, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_96);
    } else {
        v_total = sub(v_total, lcm_(v_res_96, num(3LL)));
    }
    grades(3, str("block"), num(96LL), v_res_96);
    v_res_97 = num(0);
    v_res_97 = f_work_97(num(97LL), v_rounds);
    if (N(md(v_res_97, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_97);
    } else {
        v_total = sub(v_total, lcm_(v_res_97, num(3LL)));
    }
    grades(3, str("block"), num(97LL), v_res_97);
    v_res_98 = num(0);
    v_res_98 = f_work_98(num(98LL), v_rounds);
    if (N(md(v_res_98, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_98);
    } else {
        v_total = sub(v_total, lcm_(v_res_98, num(3LL)));
    }
    grades(3, str("block"), num(98LL), v_res_98);
    v_res_99 = num(0);
    v_res_99 = f_work_99(num(99LL), v_rounds);
    if (N(md(v_res_99, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_99);
    } else {
        v_total = sub(v_total, lcm_(v_res_99, num(3LL)));
    }
    grades(3, str("block"), num(99LL), v_res_99);
    v_res_100 = num(0);
    v_res_100 = f_work_100(num(100LL), v_rounds);
    if (N(md(v_res_100, num(2LL))) == N(num(0LL))) {
        v_total = add(v_total, v_res_100);
    } else {
        v_total = sub(v_total, lcm_(v_res_100, num(3LL)));
    }
    grades(3, str("block"), num(100LL), v_res_100);
    grades(2, str("total:"), v_total);
    return 0;
}
