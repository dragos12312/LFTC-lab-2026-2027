#include <stdio.h>
#include <stdlib.h>

static void runtime_error(const char *msg) {
    fprintf(stderr, "runtime error: %s\n", msg);
    exit(1);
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

static long long read_number(void) {
    long long v;
    if (scanf("%lld", &v) != 1) runtime_error("expected a number");
    return v;
}

/* CREATE work_1 FROM a AND n TOO */
long long work_1(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 13), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100001) {
            r = dsl_mod(r, 100001);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_2 FROM a AND n TOO */
long long work_2(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 14), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100002) {
            r = dsl_mod(r, 100002);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_3 FROM a AND n TOO */
long long work_3(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 15), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100003) {
            r = dsl_mod(r, 100003);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_4 FROM a AND n TOO */
long long work_4(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 16), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100004) {
            r = dsl_mod(r, 100004);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_5 FROM a AND n TOO */
long long work_5(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 17), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100005) {
            r = dsl_mod(r, 100005);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_6 FROM a AND n TOO */
long long work_6(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 18), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100006) {
            r = dsl_mod(r, 100006);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_7 FROM a AND n TOO */
long long work_7(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 19), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100007) {
            r = dsl_mod(r, 100007);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_8 FROM a AND n TOO */
long long work_8(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 20), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100008) {
            r = dsl_mod(r, 100008);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_9 FROM a AND n TOO */
long long work_9(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 21), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100009) {
            r = dsl_mod(r, 100009);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_10 FROM a AND n TOO */
long long work_10(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 22), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100010) {
            r = dsl_mod(r, 100010);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_11 FROM a AND n TOO */
long long work_11(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 23), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100011) {
            r = dsl_mod(r, 100011);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_12 FROM a AND n TOO */
long long work_12(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 24), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100012) {
            r = dsl_mod(r, 100012);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_13 FROM a AND n TOO */
long long work_13(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 25), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100013) {
            r = dsl_mod(r, 100013);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_14 FROM a AND n TOO */
long long work_14(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 26), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100014) {
            r = dsl_mod(r, 100014);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_15 FROM a AND n TOO */
long long work_15(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 27), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100015) {
            r = dsl_mod(r, 100015);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_16 FROM a AND n TOO */
long long work_16(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 28), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100016) {
            r = dsl_mod(r, 100016);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_17 FROM a AND n TOO */
long long work_17(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 29), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100017) {
            r = dsl_mod(r, 100017);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_18 FROM a AND n TOO */
long long work_18(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 30), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100018) {
            r = dsl_mod(r, 100018);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_19 FROM a AND n TOO */
long long work_19(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 31), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100019) {
            r = dsl_mod(r, 100019);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_20 FROM a AND n TOO */
long long work_20(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 32), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100020) {
            r = dsl_mod(r, 100020);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_21 FROM a AND n TOO */
long long work_21(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 33), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100021) {
            r = dsl_mod(r, 100021);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_22 FROM a AND n TOO */
long long work_22(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 34), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100022) {
            r = dsl_mod(r, 100022);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_23 FROM a AND n TOO */
long long work_23(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 35), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100023) {
            r = dsl_mod(r, 100023);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_24 FROM a AND n TOO */
long long work_24(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 36), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100024) {
            r = dsl_mod(r, 100024);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_25 FROM a AND n TOO */
long long work_25(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 37), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100025) {
            r = dsl_mod(r, 100025);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_26 FROM a AND n TOO */
long long work_26(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 38), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100026) {
            r = dsl_mod(r, 100026);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_27 FROM a AND n TOO */
long long work_27(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 39), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100027) {
            r = dsl_mod(r, 100027);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_28 FROM a AND n TOO */
long long work_28(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 40), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100028) {
            r = dsl_mod(r, 100028);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_29 FROM a AND n TOO */
long long work_29(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 41), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100029) {
            r = dsl_mod(r, 100029);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_30 FROM a AND n TOO */
long long work_30(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 42), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100030) {
            r = dsl_mod(r, 100030);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_31 FROM a AND n TOO */
long long work_31(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 43), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100031) {
            r = dsl_mod(r, 100031);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_32 FROM a AND n TOO */
long long work_32(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 44), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100032) {
            r = dsl_mod(r, 100032);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_33 FROM a AND n TOO */
long long work_33(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 45), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100033) {
            r = dsl_mod(r, 100033);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_34 FROM a AND n TOO */
long long work_34(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 46), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100034) {
            r = dsl_mod(r, 100034);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_35 FROM a AND n TOO */
long long work_35(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 47), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100035) {
            r = dsl_mod(r, 100035);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_36 FROM a AND n TOO */
long long work_36(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 48), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100036) {
            r = dsl_mod(r, 100036);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_37 FROM a AND n TOO */
long long work_37(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 49), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100037) {
            r = dsl_mod(r, 100037);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_38 FROM a AND n TOO */
long long work_38(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 50), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100038) {
            r = dsl_mod(r, 100038);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_39 FROM a AND n TOO */
long long work_39(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 51), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100039) {
            r = dsl_mod(r, 100039);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_40 FROM a AND n TOO */
long long work_40(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 52), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100040) {
            r = dsl_mod(r, 100040);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_41 FROM a AND n TOO */
long long work_41(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 53), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100041) {
            r = dsl_mod(r, 100041);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_42 FROM a AND n TOO */
long long work_42(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 54), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100042) {
            r = dsl_mod(r, 100042);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_43 FROM a AND n TOO */
long long work_43(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 55), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100043) {
            r = dsl_mod(r, 100043);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_44 FROM a AND n TOO */
long long work_44(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 56), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100044) {
            r = dsl_mod(r, 100044);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_45 FROM a AND n TOO */
long long work_45(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 57), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100045) {
            r = dsl_mod(r, 100045);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_46 FROM a AND n TOO */
long long work_46(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 58), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100046) {
            r = dsl_mod(r, 100046);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_47 FROM a AND n TOO */
long long work_47(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 59), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100047) {
            r = dsl_mod(r, 100047);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_48 FROM a AND n TOO */
long long work_48(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 60), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100048) {
            r = dsl_mod(r, 100048);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_49 FROM a AND n TOO */
long long work_49(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 61), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100049) {
            r = dsl_mod(r, 100049);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_50 FROM a AND n TOO */
long long work_50(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 12), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100050) {
            r = dsl_mod(r, 100050);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_51 FROM a AND n TOO */
long long work_51(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 13), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100051) {
            r = dsl_mod(r, 100051);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_52 FROM a AND n TOO */
long long work_52(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 14), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100052) {
            r = dsl_mod(r, 100052);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_53 FROM a AND n TOO */
long long work_53(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 15), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100053) {
            r = dsl_mod(r, 100053);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_54 FROM a AND n TOO */
long long work_54(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 16), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100054) {
            r = dsl_mod(r, 100054);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_55 FROM a AND n TOO */
long long work_55(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 17), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100055) {
            r = dsl_mod(r, 100055);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_56 FROM a AND n TOO */
long long work_56(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 18), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100056) {
            r = dsl_mod(r, 100056);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_57 FROM a AND n TOO */
long long work_57(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 19), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100057) {
            r = dsl_mod(r, 100057);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_58 FROM a AND n TOO */
long long work_58(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 20), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100058) {
            r = dsl_mod(r, 100058);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_59 FROM a AND n TOO */
long long work_59(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 21), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100059) {
            r = dsl_mod(r, 100059);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_60 FROM a AND n TOO */
long long work_60(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 22), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100060) {
            r = dsl_mod(r, 100060);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_61 FROM a AND n TOO */
long long work_61(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 23), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100061) {
            r = dsl_mod(r, 100061);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_62 FROM a AND n TOO */
long long work_62(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 24), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100062) {
            r = dsl_mod(r, 100062);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_63 FROM a AND n TOO */
long long work_63(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 25), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100063) {
            r = dsl_mod(r, 100063);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_64 FROM a AND n TOO */
long long work_64(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 26), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100064) {
            r = dsl_mod(r, 100064);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_65 FROM a AND n TOO */
long long work_65(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 27), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100065) {
            r = dsl_mod(r, 100065);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_66 FROM a AND n TOO */
long long work_66(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 28), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100066) {
            r = dsl_mod(r, 100066);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_67 FROM a AND n TOO */
long long work_67(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 29), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100067) {
            r = dsl_mod(r, 100067);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_68 FROM a AND n TOO */
long long work_68(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 30), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100068) {
            r = dsl_mod(r, 100068);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_69 FROM a AND n TOO */
long long work_69(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 31), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100069) {
            r = dsl_mod(r, 100069);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_70 FROM a AND n TOO */
long long work_70(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 32), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100070) {
            r = dsl_mod(r, 100070);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_71 FROM a AND n TOO */
long long work_71(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 33), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100071) {
            r = dsl_mod(r, 100071);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_72 FROM a AND n TOO */
long long work_72(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 34), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100072) {
            r = dsl_mod(r, 100072);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_73 FROM a AND n TOO */
long long work_73(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 35), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100073) {
            r = dsl_mod(r, 100073);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_74 FROM a AND n TOO */
long long work_74(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 36), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100074) {
            r = dsl_mod(r, 100074);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_75 FROM a AND n TOO */
long long work_75(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 37), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100075) {
            r = dsl_mod(r, 100075);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_76 FROM a AND n TOO */
long long work_76(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 38), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100076) {
            r = dsl_mod(r, 100076);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_77 FROM a AND n TOO */
long long work_77(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 39), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100077) {
            r = dsl_mod(r, 100077);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_78 FROM a AND n TOO */
long long work_78(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 40), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100078) {
            r = dsl_mod(r, 100078);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_79 FROM a AND n TOO */
long long work_79(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 41), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100079) {
            r = dsl_mod(r, 100079);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_80 FROM a AND n TOO */
long long work_80(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 42), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100080) {
            r = dsl_mod(r, 100080);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_81 FROM a AND n TOO */
long long work_81(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 43), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100081) {
            r = dsl_mod(r, 100081);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_82 FROM a AND n TOO */
long long work_82(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 44), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100082) {
            r = dsl_mod(r, 100082);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_83 FROM a AND n TOO */
long long work_83(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 45), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100083) {
            r = dsl_mod(r, 100083);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_84 FROM a AND n TOO */
long long work_84(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 46), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100084) {
            r = dsl_mod(r, 100084);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_85 FROM a AND n TOO */
long long work_85(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 47), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100085) {
            r = dsl_mod(r, 100085);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_86 FROM a AND n TOO */
long long work_86(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 48), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100086) {
            r = dsl_mod(r, 100086);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_87 FROM a AND n TOO */
long long work_87(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 49), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100087) {
            r = dsl_mod(r, 100087);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_88 FROM a AND n TOO */
long long work_88(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 50), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100088) {
            r = dsl_mod(r, 100088);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_89 FROM a AND n TOO */
long long work_89(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 51), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100089) {
            r = dsl_mod(r, 100089);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_90 FROM a AND n TOO */
long long work_90(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 52), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100090) {
            r = dsl_mod(r, 100090);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_91 FROM a AND n TOO */
long long work_91(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 53), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100091) {
            r = dsl_mod(r, 100091);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_92 FROM a AND n TOO */
long long work_92(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 54), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100092) {
            r = dsl_mod(r, 100092);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_93 FROM a AND n TOO */
long long work_93(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 55), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100093) {
            r = dsl_mod(r, 100093);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_94 FROM a AND n TOO */
long long work_94(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 56), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100094) {
            r = dsl_mod(r, 100094);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_95 FROM a AND n TOO */
long long work_95(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 57), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100095) {
            r = dsl_mod(r, 100095);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_96 FROM a AND n TOO */
long long work_96(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 58), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100096) {
            r = dsl_mod(r, 100096);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_97 FROM a AND n TOO */
long long work_97(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 59), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100097) {
            r = dsl_mod(r, 100097);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_98 FROM a AND n TOO */
long long work_98(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 60), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100098) {
            r = dsl_mod(r, 100098);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_99 FROM a AND n TOO */
long long work_99(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 61), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100099) {
            r = dsl_mod(r, 100099);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

/* CREATE work_100 FROM a AND n TOO */
long long work_100(long long a, long long n) {
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), 12), dsl_add(dsl_mod(i, 7), 1)));
        if (r > 100100) {
            r = dsl_mod(r, 100100);
        }
        i = dsl_add(i, 1);
    }
    return r;
}

int main(void) {
    long long rounds = 0;
    long long total = 0;
    long long res_1 = 0;
    long long res_2 = 0;
    long long res_3 = 0;
    long long res_4 = 0;
    long long res_5 = 0;
    long long res_6 = 0;
    long long res_7 = 0;
    long long res_8 = 0;
    long long res_9 = 0;
    long long res_10 = 0;
    long long res_11 = 0;
    long long res_12 = 0;
    long long res_13 = 0;
    long long res_14 = 0;
    long long res_15 = 0;
    long long res_16 = 0;
    long long res_17 = 0;
    long long res_18 = 0;
    long long res_19 = 0;
    long long res_20 = 0;
    long long res_21 = 0;
    long long res_22 = 0;
    long long res_23 = 0;
    long long res_24 = 0;
    long long res_25 = 0;
    long long res_26 = 0;
    long long res_27 = 0;
    long long res_28 = 0;
    long long res_29 = 0;
    long long res_30 = 0;
    long long res_31 = 0;
    long long res_32 = 0;
    long long res_33 = 0;
    long long res_34 = 0;
    long long res_35 = 0;
    long long res_36 = 0;
    long long res_37 = 0;
    long long res_38 = 0;
    long long res_39 = 0;
    long long res_40 = 0;
    long long res_41 = 0;
    long long res_42 = 0;
    long long res_43 = 0;
    long long res_44 = 0;
    long long res_45 = 0;
    long long res_46 = 0;
    long long res_47 = 0;
    long long res_48 = 0;
    long long res_49 = 0;
    long long res_50 = 0;
    long long res_51 = 0;
    long long res_52 = 0;
    long long res_53 = 0;
    long long res_54 = 0;
    long long res_55 = 0;
    long long res_56 = 0;
    long long res_57 = 0;
    long long res_58 = 0;
    long long res_59 = 0;
    long long res_60 = 0;
    long long res_61 = 0;
    long long res_62 = 0;
    long long res_63 = 0;
    long long res_64 = 0;
    long long res_65 = 0;
    long long res_66 = 0;
    long long res_67 = 0;
    long long res_68 = 0;
    long long res_69 = 0;
    long long res_70 = 0;
    long long res_71 = 0;
    long long res_72 = 0;
    long long res_73 = 0;
    long long res_74 = 0;
    long long res_75 = 0;
    long long res_76 = 0;
    long long res_77 = 0;
    long long res_78 = 0;
    long long res_79 = 0;
    long long res_80 = 0;
    long long res_81 = 0;
    long long res_82 = 0;
    long long res_83 = 0;
    long long res_84 = 0;
    long long res_85 = 0;
    long long res_86 = 0;
    long long res_87 = 0;
    long long res_88 = 0;
    long long res_89 = 0;
    long long res_90 = 0;
    long long res_91 = 0;
    long long res_92 = 0;
    long long res_93 = 0;
    long long res_94 = 0;
    long long res_95 = 0;
    long long res_96 = 0;
    long long res_97 = 0;
    long long res_98 = 0;
    long long res_99 = 0;
    long long res_100 = 0;

    rounds = read_number();
    total = 0;

    res_1 = work_1(1, rounds);
    if (dsl_mod(res_1, 2) == 0) {
        total = dsl_add(total, res_1);
    } else {
        total = dsl_sub(total, dsl_lcm(res_1, 3));
    }
    printf("block 1 %lld\n", res_1);

    res_2 = work_2(2, rounds);
    if (dsl_mod(res_2, 2) == 0) {
        total = dsl_add(total, res_2);
    } else {
        total = dsl_sub(total, dsl_lcm(res_2, 3));
    }
    printf("block 2 %lld\n", res_2);

    res_3 = work_3(3, rounds);
    if (dsl_mod(res_3, 2) == 0) {
        total = dsl_add(total, res_3);
    } else {
        total = dsl_sub(total, dsl_lcm(res_3, 3));
    }
    printf("block 3 %lld\n", res_3);

    res_4 = work_4(4, rounds);
    if (dsl_mod(res_4, 2) == 0) {
        total = dsl_add(total, res_4);
    } else {
        total = dsl_sub(total, dsl_lcm(res_4, 3));
    }
    printf("block 4 %lld\n", res_4);

    res_5 = work_5(5, rounds);
    if (dsl_mod(res_5, 2) == 0) {
        total = dsl_add(total, res_5);
    } else {
        total = dsl_sub(total, dsl_lcm(res_5, 3));
    }
    printf("block 5 %lld\n", res_5);

    res_6 = work_6(6, rounds);
    if (dsl_mod(res_6, 2) == 0) {
        total = dsl_add(total, res_6);
    } else {
        total = dsl_sub(total, dsl_lcm(res_6, 3));
    }
    printf("block 6 %lld\n", res_6);

    res_7 = work_7(7, rounds);
    if (dsl_mod(res_7, 2) == 0) {
        total = dsl_add(total, res_7);
    } else {
        total = dsl_sub(total, dsl_lcm(res_7, 3));
    }
    printf("block 7 %lld\n", res_7);

    res_8 = work_8(8, rounds);
    if (dsl_mod(res_8, 2) == 0) {
        total = dsl_add(total, res_8);
    } else {
        total = dsl_sub(total, dsl_lcm(res_8, 3));
    }
    printf("block 8 %lld\n", res_8);

    res_9 = work_9(9, rounds);
    if (dsl_mod(res_9, 2) == 0) {
        total = dsl_add(total, res_9);
    } else {
        total = dsl_sub(total, dsl_lcm(res_9, 3));
    }
    printf("block 9 %lld\n", res_9);

    res_10 = work_10(10, rounds);
    if (dsl_mod(res_10, 2) == 0) {
        total = dsl_add(total, res_10);
    } else {
        total = dsl_sub(total, dsl_lcm(res_10, 3));
    }
    printf("block 10 %lld\n", res_10);

    res_11 = work_11(11, rounds);
    if (dsl_mod(res_11, 2) == 0) {
        total = dsl_add(total, res_11);
    } else {
        total = dsl_sub(total, dsl_lcm(res_11, 3));
    }
    printf("block 11 %lld\n", res_11);

    res_12 = work_12(12, rounds);
    if (dsl_mod(res_12, 2) == 0) {
        total = dsl_add(total, res_12);
    } else {
        total = dsl_sub(total, dsl_lcm(res_12, 3));
    }
    printf("block 12 %lld\n", res_12);

    res_13 = work_13(13, rounds);
    if (dsl_mod(res_13, 2) == 0) {
        total = dsl_add(total, res_13);
    } else {
        total = dsl_sub(total, dsl_lcm(res_13, 3));
    }
    printf("block 13 %lld\n", res_13);

    res_14 = work_14(14, rounds);
    if (dsl_mod(res_14, 2) == 0) {
        total = dsl_add(total, res_14);
    } else {
        total = dsl_sub(total, dsl_lcm(res_14, 3));
    }
    printf("block 14 %lld\n", res_14);

    res_15 = work_15(15, rounds);
    if (dsl_mod(res_15, 2) == 0) {
        total = dsl_add(total, res_15);
    } else {
        total = dsl_sub(total, dsl_lcm(res_15, 3));
    }
    printf("block 15 %lld\n", res_15);

    res_16 = work_16(16, rounds);
    if (dsl_mod(res_16, 2) == 0) {
        total = dsl_add(total, res_16);
    } else {
        total = dsl_sub(total, dsl_lcm(res_16, 3));
    }
    printf("block 16 %lld\n", res_16);

    res_17 = work_17(17, rounds);
    if (dsl_mod(res_17, 2) == 0) {
        total = dsl_add(total, res_17);
    } else {
        total = dsl_sub(total, dsl_lcm(res_17, 3));
    }
    printf("block 17 %lld\n", res_17);

    res_18 = work_18(18, rounds);
    if (dsl_mod(res_18, 2) == 0) {
        total = dsl_add(total, res_18);
    } else {
        total = dsl_sub(total, dsl_lcm(res_18, 3));
    }
    printf("block 18 %lld\n", res_18);

    res_19 = work_19(19, rounds);
    if (dsl_mod(res_19, 2) == 0) {
        total = dsl_add(total, res_19);
    } else {
        total = dsl_sub(total, dsl_lcm(res_19, 3));
    }
    printf("block 19 %lld\n", res_19);

    res_20 = work_20(20, rounds);
    if (dsl_mod(res_20, 2) == 0) {
        total = dsl_add(total, res_20);
    } else {
        total = dsl_sub(total, dsl_lcm(res_20, 3));
    }
    printf("block 20 %lld\n", res_20);

    res_21 = work_21(21, rounds);
    if (dsl_mod(res_21, 2) == 0) {
        total = dsl_add(total, res_21);
    } else {
        total = dsl_sub(total, dsl_lcm(res_21, 3));
    }
    printf("block 21 %lld\n", res_21);

    res_22 = work_22(22, rounds);
    if (dsl_mod(res_22, 2) == 0) {
        total = dsl_add(total, res_22);
    } else {
        total = dsl_sub(total, dsl_lcm(res_22, 3));
    }
    printf("block 22 %lld\n", res_22);

    res_23 = work_23(23, rounds);
    if (dsl_mod(res_23, 2) == 0) {
        total = dsl_add(total, res_23);
    } else {
        total = dsl_sub(total, dsl_lcm(res_23, 3));
    }
    printf("block 23 %lld\n", res_23);

    res_24 = work_24(24, rounds);
    if (dsl_mod(res_24, 2) == 0) {
        total = dsl_add(total, res_24);
    } else {
        total = dsl_sub(total, dsl_lcm(res_24, 3));
    }
    printf("block 24 %lld\n", res_24);

    res_25 = work_25(25, rounds);
    if (dsl_mod(res_25, 2) == 0) {
        total = dsl_add(total, res_25);
    } else {
        total = dsl_sub(total, dsl_lcm(res_25, 3));
    }
    printf("block 25 %lld\n", res_25);

    res_26 = work_26(26, rounds);
    if (dsl_mod(res_26, 2) == 0) {
        total = dsl_add(total, res_26);
    } else {
        total = dsl_sub(total, dsl_lcm(res_26, 3));
    }
    printf("block 26 %lld\n", res_26);

    res_27 = work_27(27, rounds);
    if (dsl_mod(res_27, 2) == 0) {
        total = dsl_add(total, res_27);
    } else {
        total = dsl_sub(total, dsl_lcm(res_27, 3));
    }
    printf("block 27 %lld\n", res_27);

    res_28 = work_28(28, rounds);
    if (dsl_mod(res_28, 2) == 0) {
        total = dsl_add(total, res_28);
    } else {
        total = dsl_sub(total, dsl_lcm(res_28, 3));
    }
    printf("block 28 %lld\n", res_28);

    res_29 = work_29(29, rounds);
    if (dsl_mod(res_29, 2) == 0) {
        total = dsl_add(total, res_29);
    } else {
        total = dsl_sub(total, dsl_lcm(res_29, 3));
    }
    printf("block 29 %lld\n", res_29);

    res_30 = work_30(30, rounds);
    if (dsl_mod(res_30, 2) == 0) {
        total = dsl_add(total, res_30);
    } else {
        total = dsl_sub(total, dsl_lcm(res_30, 3));
    }
    printf("block 30 %lld\n", res_30);

    res_31 = work_31(31, rounds);
    if (dsl_mod(res_31, 2) == 0) {
        total = dsl_add(total, res_31);
    } else {
        total = dsl_sub(total, dsl_lcm(res_31, 3));
    }
    printf("block 31 %lld\n", res_31);

    res_32 = work_32(32, rounds);
    if (dsl_mod(res_32, 2) == 0) {
        total = dsl_add(total, res_32);
    } else {
        total = dsl_sub(total, dsl_lcm(res_32, 3));
    }
    printf("block 32 %lld\n", res_32);

    res_33 = work_33(33, rounds);
    if (dsl_mod(res_33, 2) == 0) {
        total = dsl_add(total, res_33);
    } else {
        total = dsl_sub(total, dsl_lcm(res_33, 3));
    }
    printf("block 33 %lld\n", res_33);

    res_34 = work_34(34, rounds);
    if (dsl_mod(res_34, 2) == 0) {
        total = dsl_add(total, res_34);
    } else {
        total = dsl_sub(total, dsl_lcm(res_34, 3));
    }
    printf("block 34 %lld\n", res_34);

    res_35 = work_35(35, rounds);
    if (dsl_mod(res_35, 2) == 0) {
        total = dsl_add(total, res_35);
    } else {
        total = dsl_sub(total, dsl_lcm(res_35, 3));
    }
    printf("block 35 %lld\n", res_35);

    res_36 = work_36(36, rounds);
    if (dsl_mod(res_36, 2) == 0) {
        total = dsl_add(total, res_36);
    } else {
        total = dsl_sub(total, dsl_lcm(res_36, 3));
    }
    printf("block 36 %lld\n", res_36);

    res_37 = work_37(37, rounds);
    if (dsl_mod(res_37, 2) == 0) {
        total = dsl_add(total, res_37);
    } else {
        total = dsl_sub(total, dsl_lcm(res_37, 3));
    }
    printf("block 37 %lld\n", res_37);

    res_38 = work_38(38, rounds);
    if (dsl_mod(res_38, 2) == 0) {
        total = dsl_add(total, res_38);
    } else {
        total = dsl_sub(total, dsl_lcm(res_38, 3));
    }
    printf("block 38 %lld\n", res_38);

    res_39 = work_39(39, rounds);
    if (dsl_mod(res_39, 2) == 0) {
        total = dsl_add(total, res_39);
    } else {
        total = dsl_sub(total, dsl_lcm(res_39, 3));
    }
    printf("block 39 %lld\n", res_39);

    res_40 = work_40(40, rounds);
    if (dsl_mod(res_40, 2) == 0) {
        total = dsl_add(total, res_40);
    } else {
        total = dsl_sub(total, dsl_lcm(res_40, 3));
    }
    printf("block 40 %lld\n", res_40);

    res_41 = work_41(41, rounds);
    if (dsl_mod(res_41, 2) == 0) {
        total = dsl_add(total, res_41);
    } else {
        total = dsl_sub(total, dsl_lcm(res_41, 3));
    }
    printf("block 41 %lld\n", res_41);

    res_42 = work_42(42, rounds);
    if (dsl_mod(res_42, 2) == 0) {
        total = dsl_add(total, res_42);
    } else {
        total = dsl_sub(total, dsl_lcm(res_42, 3));
    }
    printf("block 42 %lld\n", res_42);

    res_43 = work_43(43, rounds);
    if (dsl_mod(res_43, 2) == 0) {
        total = dsl_add(total, res_43);
    } else {
        total = dsl_sub(total, dsl_lcm(res_43, 3));
    }
    printf("block 43 %lld\n", res_43);

    res_44 = work_44(44, rounds);
    if (dsl_mod(res_44, 2) == 0) {
        total = dsl_add(total, res_44);
    } else {
        total = dsl_sub(total, dsl_lcm(res_44, 3));
    }
    printf("block 44 %lld\n", res_44);

    res_45 = work_45(45, rounds);
    if (dsl_mod(res_45, 2) == 0) {
        total = dsl_add(total, res_45);
    } else {
        total = dsl_sub(total, dsl_lcm(res_45, 3));
    }
    printf("block 45 %lld\n", res_45);

    res_46 = work_46(46, rounds);
    if (dsl_mod(res_46, 2) == 0) {
        total = dsl_add(total, res_46);
    } else {
        total = dsl_sub(total, dsl_lcm(res_46, 3));
    }
    printf("block 46 %lld\n", res_46);

    res_47 = work_47(47, rounds);
    if (dsl_mod(res_47, 2) == 0) {
        total = dsl_add(total, res_47);
    } else {
        total = dsl_sub(total, dsl_lcm(res_47, 3));
    }
    printf("block 47 %lld\n", res_47);

    res_48 = work_48(48, rounds);
    if (dsl_mod(res_48, 2) == 0) {
        total = dsl_add(total, res_48);
    } else {
        total = dsl_sub(total, dsl_lcm(res_48, 3));
    }
    printf("block 48 %lld\n", res_48);

    res_49 = work_49(49, rounds);
    if (dsl_mod(res_49, 2) == 0) {
        total = dsl_add(total, res_49);
    } else {
        total = dsl_sub(total, dsl_lcm(res_49, 3));
    }
    printf("block 49 %lld\n", res_49);

    res_50 = work_50(50, rounds);
    if (dsl_mod(res_50, 2) == 0) {
        total = dsl_add(total, res_50);
    } else {
        total = dsl_sub(total, dsl_lcm(res_50, 3));
    }
    printf("block 50 %lld\n", res_50);

    res_51 = work_51(51, rounds);
    if (dsl_mod(res_51, 2) == 0) {
        total = dsl_add(total, res_51);
    } else {
        total = dsl_sub(total, dsl_lcm(res_51, 3));
    }
    printf("block 51 %lld\n", res_51);

    res_52 = work_52(52, rounds);
    if (dsl_mod(res_52, 2) == 0) {
        total = dsl_add(total, res_52);
    } else {
        total = dsl_sub(total, dsl_lcm(res_52, 3));
    }
    printf("block 52 %lld\n", res_52);

    res_53 = work_53(53, rounds);
    if (dsl_mod(res_53, 2) == 0) {
        total = dsl_add(total, res_53);
    } else {
        total = dsl_sub(total, dsl_lcm(res_53, 3));
    }
    printf("block 53 %lld\n", res_53);

    res_54 = work_54(54, rounds);
    if (dsl_mod(res_54, 2) == 0) {
        total = dsl_add(total, res_54);
    } else {
        total = dsl_sub(total, dsl_lcm(res_54, 3));
    }
    printf("block 54 %lld\n", res_54);

    res_55 = work_55(55, rounds);
    if (dsl_mod(res_55, 2) == 0) {
        total = dsl_add(total, res_55);
    } else {
        total = dsl_sub(total, dsl_lcm(res_55, 3));
    }
    printf("block 55 %lld\n", res_55);

    res_56 = work_56(56, rounds);
    if (dsl_mod(res_56, 2) == 0) {
        total = dsl_add(total, res_56);
    } else {
        total = dsl_sub(total, dsl_lcm(res_56, 3));
    }
    printf("block 56 %lld\n", res_56);

    res_57 = work_57(57, rounds);
    if (dsl_mod(res_57, 2) == 0) {
        total = dsl_add(total, res_57);
    } else {
        total = dsl_sub(total, dsl_lcm(res_57, 3));
    }
    printf("block 57 %lld\n", res_57);

    res_58 = work_58(58, rounds);
    if (dsl_mod(res_58, 2) == 0) {
        total = dsl_add(total, res_58);
    } else {
        total = dsl_sub(total, dsl_lcm(res_58, 3));
    }
    printf("block 58 %lld\n", res_58);

    res_59 = work_59(59, rounds);
    if (dsl_mod(res_59, 2) == 0) {
        total = dsl_add(total, res_59);
    } else {
        total = dsl_sub(total, dsl_lcm(res_59, 3));
    }
    printf("block 59 %lld\n", res_59);

    res_60 = work_60(60, rounds);
    if (dsl_mod(res_60, 2) == 0) {
        total = dsl_add(total, res_60);
    } else {
        total = dsl_sub(total, dsl_lcm(res_60, 3));
    }
    printf("block 60 %lld\n", res_60);

    res_61 = work_61(61, rounds);
    if (dsl_mod(res_61, 2) == 0) {
        total = dsl_add(total, res_61);
    } else {
        total = dsl_sub(total, dsl_lcm(res_61, 3));
    }
    printf("block 61 %lld\n", res_61);

    res_62 = work_62(62, rounds);
    if (dsl_mod(res_62, 2) == 0) {
        total = dsl_add(total, res_62);
    } else {
        total = dsl_sub(total, dsl_lcm(res_62, 3));
    }
    printf("block 62 %lld\n", res_62);

    res_63 = work_63(63, rounds);
    if (dsl_mod(res_63, 2) == 0) {
        total = dsl_add(total, res_63);
    } else {
        total = dsl_sub(total, dsl_lcm(res_63, 3));
    }
    printf("block 63 %lld\n", res_63);

    res_64 = work_64(64, rounds);
    if (dsl_mod(res_64, 2) == 0) {
        total = dsl_add(total, res_64);
    } else {
        total = dsl_sub(total, dsl_lcm(res_64, 3));
    }
    printf("block 64 %lld\n", res_64);

    res_65 = work_65(65, rounds);
    if (dsl_mod(res_65, 2) == 0) {
        total = dsl_add(total, res_65);
    } else {
        total = dsl_sub(total, dsl_lcm(res_65, 3));
    }
    printf("block 65 %lld\n", res_65);

    res_66 = work_66(66, rounds);
    if (dsl_mod(res_66, 2) == 0) {
        total = dsl_add(total, res_66);
    } else {
        total = dsl_sub(total, dsl_lcm(res_66, 3));
    }
    printf("block 66 %lld\n", res_66);

    res_67 = work_67(67, rounds);
    if (dsl_mod(res_67, 2) == 0) {
        total = dsl_add(total, res_67);
    } else {
        total = dsl_sub(total, dsl_lcm(res_67, 3));
    }
    printf("block 67 %lld\n", res_67);

    res_68 = work_68(68, rounds);
    if (dsl_mod(res_68, 2) == 0) {
        total = dsl_add(total, res_68);
    } else {
        total = dsl_sub(total, dsl_lcm(res_68, 3));
    }
    printf("block 68 %lld\n", res_68);

    res_69 = work_69(69, rounds);
    if (dsl_mod(res_69, 2) == 0) {
        total = dsl_add(total, res_69);
    } else {
        total = dsl_sub(total, dsl_lcm(res_69, 3));
    }
    printf("block 69 %lld\n", res_69);

    res_70 = work_70(70, rounds);
    if (dsl_mod(res_70, 2) == 0) {
        total = dsl_add(total, res_70);
    } else {
        total = dsl_sub(total, dsl_lcm(res_70, 3));
    }
    printf("block 70 %lld\n", res_70);

    res_71 = work_71(71, rounds);
    if (dsl_mod(res_71, 2) == 0) {
        total = dsl_add(total, res_71);
    } else {
        total = dsl_sub(total, dsl_lcm(res_71, 3));
    }
    printf("block 71 %lld\n", res_71);

    res_72 = work_72(72, rounds);
    if (dsl_mod(res_72, 2) == 0) {
        total = dsl_add(total, res_72);
    } else {
        total = dsl_sub(total, dsl_lcm(res_72, 3));
    }
    printf("block 72 %lld\n", res_72);

    res_73 = work_73(73, rounds);
    if (dsl_mod(res_73, 2) == 0) {
        total = dsl_add(total, res_73);
    } else {
        total = dsl_sub(total, dsl_lcm(res_73, 3));
    }
    printf("block 73 %lld\n", res_73);

    res_74 = work_74(74, rounds);
    if (dsl_mod(res_74, 2) == 0) {
        total = dsl_add(total, res_74);
    } else {
        total = dsl_sub(total, dsl_lcm(res_74, 3));
    }
    printf("block 74 %lld\n", res_74);

    res_75 = work_75(75, rounds);
    if (dsl_mod(res_75, 2) == 0) {
        total = dsl_add(total, res_75);
    } else {
        total = dsl_sub(total, dsl_lcm(res_75, 3));
    }
    printf("block 75 %lld\n", res_75);

    res_76 = work_76(76, rounds);
    if (dsl_mod(res_76, 2) == 0) {
        total = dsl_add(total, res_76);
    } else {
        total = dsl_sub(total, dsl_lcm(res_76, 3));
    }
    printf("block 76 %lld\n", res_76);

    res_77 = work_77(77, rounds);
    if (dsl_mod(res_77, 2) == 0) {
        total = dsl_add(total, res_77);
    } else {
        total = dsl_sub(total, dsl_lcm(res_77, 3));
    }
    printf("block 77 %lld\n", res_77);

    res_78 = work_78(78, rounds);
    if (dsl_mod(res_78, 2) == 0) {
        total = dsl_add(total, res_78);
    } else {
        total = dsl_sub(total, dsl_lcm(res_78, 3));
    }
    printf("block 78 %lld\n", res_78);

    res_79 = work_79(79, rounds);
    if (dsl_mod(res_79, 2) == 0) {
        total = dsl_add(total, res_79);
    } else {
        total = dsl_sub(total, dsl_lcm(res_79, 3));
    }
    printf("block 79 %lld\n", res_79);

    res_80 = work_80(80, rounds);
    if (dsl_mod(res_80, 2) == 0) {
        total = dsl_add(total, res_80);
    } else {
        total = dsl_sub(total, dsl_lcm(res_80, 3));
    }
    printf("block 80 %lld\n", res_80);

    res_81 = work_81(81, rounds);
    if (dsl_mod(res_81, 2) == 0) {
        total = dsl_add(total, res_81);
    } else {
        total = dsl_sub(total, dsl_lcm(res_81, 3));
    }
    printf("block 81 %lld\n", res_81);

    res_82 = work_82(82, rounds);
    if (dsl_mod(res_82, 2) == 0) {
        total = dsl_add(total, res_82);
    } else {
        total = dsl_sub(total, dsl_lcm(res_82, 3));
    }
    printf("block 82 %lld\n", res_82);

    res_83 = work_83(83, rounds);
    if (dsl_mod(res_83, 2) == 0) {
        total = dsl_add(total, res_83);
    } else {
        total = dsl_sub(total, dsl_lcm(res_83, 3));
    }
    printf("block 83 %lld\n", res_83);

    res_84 = work_84(84, rounds);
    if (dsl_mod(res_84, 2) == 0) {
        total = dsl_add(total, res_84);
    } else {
        total = dsl_sub(total, dsl_lcm(res_84, 3));
    }
    printf("block 84 %lld\n", res_84);

    res_85 = work_85(85, rounds);
    if (dsl_mod(res_85, 2) == 0) {
        total = dsl_add(total, res_85);
    } else {
        total = dsl_sub(total, dsl_lcm(res_85, 3));
    }
    printf("block 85 %lld\n", res_85);

    res_86 = work_86(86, rounds);
    if (dsl_mod(res_86, 2) == 0) {
        total = dsl_add(total, res_86);
    } else {
        total = dsl_sub(total, dsl_lcm(res_86, 3));
    }
    printf("block 86 %lld\n", res_86);

    res_87 = work_87(87, rounds);
    if (dsl_mod(res_87, 2) == 0) {
        total = dsl_add(total, res_87);
    } else {
        total = dsl_sub(total, dsl_lcm(res_87, 3));
    }
    printf("block 87 %lld\n", res_87);

    res_88 = work_88(88, rounds);
    if (dsl_mod(res_88, 2) == 0) {
        total = dsl_add(total, res_88);
    } else {
        total = dsl_sub(total, dsl_lcm(res_88, 3));
    }
    printf("block 88 %lld\n", res_88);

    res_89 = work_89(89, rounds);
    if (dsl_mod(res_89, 2) == 0) {
        total = dsl_add(total, res_89);
    } else {
        total = dsl_sub(total, dsl_lcm(res_89, 3));
    }
    printf("block 89 %lld\n", res_89);

    res_90 = work_90(90, rounds);
    if (dsl_mod(res_90, 2) == 0) {
        total = dsl_add(total, res_90);
    } else {
        total = dsl_sub(total, dsl_lcm(res_90, 3));
    }
    printf("block 90 %lld\n", res_90);

    res_91 = work_91(91, rounds);
    if (dsl_mod(res_91, 2) == 0) {
        total = dsl_add(total, res_91);
    } else {
        total = dsl_sub(total, dsl_lcm(res_91, 3));
    }
    printf("block 91 %lld\n", res_91);

    res_92 = work_92(92, rounds);
    if (dsl_mod(res_92, 2) == 0) {
        total = dsl_add(total, res_92);
    } else {
        total = dsl_sub(total, dsl_lcm(res_92, 3));
    }
    printf("block 92 %lld\n", res_92);

    res_93 = work_93(93, rounds);
    if (dsl_mod(res_93, 2) == 0) {
        total = dsl_add(total, res_93);
    } else {
        total = dsl_sub(total, dsl_lcm(res_93, 3));
    }
    printf("block 93 %lld\n", res_93);

    res_94 = work_94(94, rounds);
    if (dsl_mod(res_94, 2) == 0) {
        total = dsl_add(total, res_94);
    } else {
        total = dsl_sub(total, dsl_lcm(res_94, 3));
    }
    printf("block 94 %lld\n", res_94);

    res_95 = work_95(95, rounds);
    if (dsl_mod(res_95, 2) == 0) {
        total = dsl_add(total, res_95);
    } else {
        total = dsl_sub(total, dsl_lcm(res_95, 3));
    }
    printf("block 95 %lld\n", res_95);

    res_96 = work_96(96, rounds);
    if (dsl_mod(res_96, 2) == 0) {
        total = dsl_add(total, res_96);
    } else {
        total = dsl_sub(total, dsl_lcm(res_96, 3));
    }
    printf("block 96 %lld\n", res_96);

    res_97 = work_97(97, rounds);
    if (dsl_mod(res_97, 2) == 0) {
        total = dsl_add(total, res_97);
    } else {
        total = dsl_sub(total, dsl_lcm(res_97, 3));
    }
    printf("block 97 %lld\n", res_97);

    res_98 = work_98(98, rounds);
    if (dsl_mod(res_98, 2) == 0) {
        total = dsl_add(total, res_98);
    } else {
        total = dsl_sub(total, dsl_lcm(res_98, 3));
    }
    printf("block 98 %lld\n", res_98);

    res_99 = work_99(99, rounds);
    if (dsl_mod(res_99, 2) == 0) {
        total = dsl_add(total, res_99);
    } else {
        total = dsl_sub(total, dsl_lcm(res_99, 3));
    }
    printf("block 99 %lld\n", res_99);

    res_100 = work_100(100, rounds);
    if (dsl_mod(res_100, 2) == 0) {
        total = dsl_add(total, res_100);
    } else {
        total = dsl_sub(total, dsl_lcm(res_100, 3));
    }
    printf("block 100 %lld\n", res_100);

    printf("total: %lld\n", total);
    return 0;
}
