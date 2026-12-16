# lab 8, makes the very big programs for the time comparison
# a big program is a header, n copies of the same block (with different numbers in it) and a footer
# it writes 2 files:
#   programs/big_<n>.txt - the program in the mini language (this goes to the yacc translator)
#   genai/big_<n>.c      - the genai translation of it
# the genai cant take a program with 100000 lines in the chat, so we gave it the header, one block
# and the footer with the placeholders (prompt 6 in the documentation) and the C it gave back is
# copied below as it was. here we only fill in the numbers, the same way as for the mini language
# usage: py -3.12 gen_big.py <number of blocks>
# run the program with how many rounds every function does, for example: echo 20000 | big_1000.exe

import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

DSL_HEADER = """RECRUIT rounds AS NUMBER
RECRUIT total AS NUMBER
SHOVE rounds
total INHERITS 0
"""

DSL_BLOCK = """
CREATE work_{K} FROM a AND n TOO
GENESIS
    RECRUIT r AS NUMBER
    RECRUIT i AS NUMBER
    r INHERITS 0
    i INHERITS 0
    GRIND i MOGGED n NONSTOP
        r INHERITS r ANNEX FROM a ANNEX i TOO SIMILARITY {C1} MULTIPLY FROM i BONUS 7 ANNEX 1 TOO
        CONVICTED r MOG {C2} GUILTY
            r INHERITS r BONUS {C2}
        APOCALYPSE
        i INHERITS i ANNEX 1
    APOCALYPSE
    STEAL r
APOCALYPSE

RECRUIT res_{K} AS NUMBER
res_{K} INHERITS work_{K} FROM {K} AND rounds TOO
CONVICTED res_{K} BONUS 2 SAME 0 GUILTY
    total INHERITS total ANNEX res_{K}
INNOCENT
    total INHERITS total INDEPENDENCE res_{K} DIFF 3
APOCALYPSE
GRADES "block" AND {K} AND res_{K}
"""

DSL_FOOTER = """
GRADES "total:" AND total
"""

# ---- what genai gave back for the header, the block and the footer (prompt 6) ----
# the helpers at the top are the same ones it used in p2.c after the fix (prompt 5)

C_HELPERS = """#include <stdio.h>
#include <stdlib.h>

static void runtime_error(const char *msg) {
    fprintf(stderr, "runtime error: %s\\n", msg);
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
"""

# one function per block, they go before main
C_FUNCTION = """
/* CREATE work_{K} FROM a AND n TOO */
long long work_{K}(long long a, long long n) {{
    long long r = 0;
    long long i = 0;
    r = 0;
    i = 0;
    while (i < n) {{
        r = dsl_add(r, dsl_mul(dsl_gcd_op(dsl_add(a, i), {C1}), dsl_add(dsl_mod(i, 7), 1)));
        if (r > {C2}) {{
            r = dsl_mod(r, {C2});
        }}
        i = dsl_add(i, 1);
    }}
    return r;
}}
"""

C_MAIN_START = """
int main(void) {
    long long rounds = 0;
    long long total = 0;
"""

# one declaration per block at the start of main, like in p2.c
C_DECLARATION = """    long long res_{K} = 0;
"""

C_MAIN_HEADER = """
    rounds = read_number();
    total = 0;
"""

C_MAIN_BLOCK = """
    res_{K} = work_{K}({K}, rounds);
    if (dsl_mod(res_{K}, 2) == 0) {{
        total = dsl_add(total, res_{K});
    }} else {{
        total = dsl_sub(total, dsl_lcm(res_{K}, 3));
    }}
    printf("block {K} %lld\\n", res_{K});
"""

C_MAIN_END = """
    printf("total: %lld\\n", total);
    return 0;
}
"""


def numbers(k):
    # the constants of block k, so the blocks are not all the same
    return {"K": k, "C1": 12 + k % 50, "C2": 100000 + k}


def make(n):
    blocks = [numbers(k) for k in range(1, n + 1)]
    dsl = DSL_HEADER + "".join(DSL_BLOCK.format(**b) for b in blocks) + DSL_FOOTER
    c = (C_HELPERS + "".join(C_FUNCTION.format(**b) for b in blocks) + C_MAIN_START +
         "".join(C_DECLARATION.format(**b) for b in blocks) + C_MAIN_HEADER +
         "".join(C_MAIN_BLOCK.format(**b) for b in blocks) + C_MAIN_END)
    return dsl, c


def main():
    if len(sys.argv) < 2:
        print("usage: py -3.12 gen_big.py <number of blocks>")
        return
    n = int(sys.argv[1])
    dsl, c = make(n)
    dsl_file = os.path.join(HERE, "programs", "big_" + str(n) + ".txt")
    c_file = os.path.join(HERE, "genai", "big_" + str(n) + ".c")
    with open(dsl_file, "w") as f:
        f.write(dsl)
    with open(c_file, "w") as f:
        f.write(c)
    print(dsl_file + ": " + str(dsl.count("\n")) + " lines")
    print(c_file + ": " + str(c.count("\n")) + " lines")


if __name__ == "__main__":
    main()
