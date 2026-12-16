# lab 8 translator, mini language -> C, made with yacc (ply again, like lab 6)
# this is the "yacc" side of the comparison, the genai side is in the genai folder
# how it goes:
# 1. the lab 5 scanner makes the PIF and ST
# 2. yacc parses the PIF with the lab 6 grammar, but now every rule has an action
# 3. the actions build the C code bottom up: expressions become C expressions right away,
#    statements become small tuples because a RECRUIT or a STEAL means something different
#    inside a function than in main, and we only know that when the CREATE gets reduced
# 4. at the end we write one .c file: the runtime, the globals, the functions and main
# the translator doesnt know the types (a function can give back a number or a string)
# so every value is a V struct (number, string or squad) and the runtime checks it when running
# usage: py -3.12 translator.py <program file> [output .c file]

import os
import sys

from ply import yacc
from scanner import scan, read_tokens

HERE = os.path.dirname(os.path.abspath(__file__))


# the runtime that goes at the top of every generated file
# numbers are 64 bit and they wrap around on overflow (we do + - * on unsigned so its not UB)
RUNTIME = r'''#include <stdio.h>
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
'''

# what each operator turns into in C (names of the runtime functions)
OPS = {
    "ANNEX": "add", "INDEPENDENCE": "sub",
    "MULTIPLY": "mul", "SPLIT": "dv", "BONUS": "md",
    "SIMILARITY": "gcd_", "DIFF": "lcm_", "STATS": "pw",
}
COMPARE = {"SAME": "==", "OPPOSE": "!=", "MOG": ">", "MOGGED": "<", "HTN": ">=", "LTN": "<="}


def var(name):
    # prefix so a variable called int or printf doesnt break the C code
    return "v_" + name


def fun(name):
    return "f_" + name


class Token:
    def __init__(self, type, value, lineno, lexpos):
        self.type = type
        self.value = value
        self.lineno = lineno
        self.lexpos = lexpos


class PifLexer:
    # same as lab 6, gives yacc the PIF one token at a time
    def __init__(self, pif, st):
        self.pif = pif
        self.st = st
        self.i = 0

    def token(self):
        if self.i >= len(self.pif):
            return None
        tok, code, pos, line = self.pif[self.i]
        if code == 0:
            kind, value = "identifier", self.st.get(pos)
        elif code == 1:
            kind, value = "constant", self.st.get(pos)
        else:
            kind, value = tok, tok
        t = Token(kind, value, line, self.i)
        self.i += 1
        return t


# ---- the grammar with the actions, same productions as lab 6 grammar.txt ----

tokens = [t for t in read_tokens(os.path.join(HERE, "tokens.txt"))]
start = "program"


def p_program(p):
    "program : statement_list"
    p[0] = p[1]


def p_statement_list(p):
    """statement_list : statement statement_list
                      | """
    p[0] = [p[1]] + p[2] if len(p) == 3 else []


def p_statement(p):
    """statement : decl_stmt
                 | assign_stmt
                 | input_stmt
                 | output_stmt
                 | if_stmt
                 | while_stmt
                 | def_stmt
                 | return_stmt
                 | call_stmt"""
    p[0] = p[1]


def p_decl_stmt(p):
    "decl_stmt : RECRUIT identifier AS type"
    p[0] = ("decl", p[2], p[4])


def p_type(p):
    """type : NUMBER
            | SQUAD"""
    p[0] = p[1]


def p_assign_stmt(p):
    "assign_stmt : variable INHERITS expression"
    name, index = p[1]
    if index is None:
        p[0] = ("code", var(name) + " = " + p[3] + ";")
    else:
        p[0] = ("code", "set_at(" + var(name) + ", " + index + ", " + p[3] + ");")


def p_variable(p):
    """variable : identifier
                | identifier AT term"""
    # we keep the name and the index separate, assign and SHOVE need them like that
    p[0] = (p[1], p[3] if len(p) == 4 else None)


def p_input_stmt(p):
    "input_stmt : SHOVE variable"
    name, index = p[2]
    if index is None:
        p[0] = ("code", var(name) + " = input();")
    else:
        p[0] = ("code", "set_at(" + var(name) + ", " + index + ", input());")


def p_output_stmt(p):
    "output_stmt : GRADES expression expression_tail"
    values = [p[2]] + p[3]
    p[0] = ("code", "grades(" + str(len(values)) + ", " + ", ".join(values) + ");")


def p_expression_tail(p):
    """expression_tail : AND expression expression_tail
                       | """
    p[0] = [p[2]] + p[3] if len(p) == 4 else []


def p_return_stmt(p):
    "return_stmt : STEAL expression"
    p[0] = ("return", p[2])


def p_if_stmt(p):
    "if_stmt : CONVICTED condition GUILTY statement_list else_part APOCALYPSE"
    p[0] = ("if", p[2], p[4], p[5])


def p_else_part(p):
    """else_part : INNOCENT statement_list
                 | """
    p[0] = p[2] if len(p) == 3 else None


def p_while_stmt(p):
    "while_stmt : GRIND condition NONSTOP statement_list APOCALYPSE"
    p[0] = ("while", p[2], p[4])


def p_def_stmt(p):
    "def_stmt : CREATE identifier FROM parameters_opt TOO GENESIS statement_list APOCALYPSE"
    p[0] = ("def", p[2], p[4], p[7])


def p_parameters_opt(p):
    """parameters_opt : parameters
                      | """
    p[0] = p[1] if len(p) == 2 else []


def p_parameters(p):
    "parameters : identifier parameters_tail"
    p[0] = [p[1]] + p[2]


def p_parameters_tail(p):
    """parameters_tail : AND identifier parameters_tail
                       | """
    p[0] = [p[2]] + p[3] if len(p) == 4 else []


def p_call_stmt(p):
    "call_stmt : function_call"
    p[0] = ("code", p[1] + ";")


def p_expression(p):
    "expression : add_expr"
    p[0] = p[1]


def p_binary(p):
    """add_expr : add_expr add_op mul_expr
       mul_expr : mul_expr mul_op math_expr
       math_expr : math_expr math_op term"""
    # left recursion so its already left to right, the precedence comes from the levels
    p[0] = OPS[p[2]] + "(" + p[1] + ", " + p[3] + ")"


def p_single(p):
    """add_expr : mul_expr
       mul_expr : math_expr
       math_expr : term
       term : function_call
            | squad_access
            | squad_literal"""
    p[0] = p[1]


def p_term_identifier(p):
    "term : identifier"
    p[0] = var(p[1])


def p_term_constant(p):
    "term : constant"
    if p[1].startswith('"'):
        p[0] = "str(" + p[1] + ")"
    else:
        p[0] = "num(" + p[1] + "LL)"


def p_term_paren(p):
    "term : FROM expression TOO"
    p[0] = p[2]


def p_function_call(p):
    "function_call : identifier FROM arguments_opt TOO"
    p[0] = fun(p[1]) + "(" + ", ".join(p[3]) + ")"


def p_squad_access(p):
    "squad_access : identifier AT term"
    p[0] = "at(" + var(p[1]) + ", " + p[3] + ")"


def p_squad_literal(p):
    "squad_literal : GANG arguments_opt SCATTER"
    p[0] = "gang(" + ", ".join([str(len(p[2]))] + p[2]) + ")"


def p_arguments_opt(p):
    """arguments_opt : arguments
                     | """
    p[0] = p[1] if len(p) == 2 else []


def p_arguments(p):
    "arguments : expression arguments_tail"
    p[0] = [p[1]] + p[2]


def p_arguments_tail(p):
    """arguments_tail : AND expression arguments_tail
                      | """
    p[0] = [p[2]] + p[3] if len(p) == 4 else []


def p_condition(p):
    "condition : expression comparison_op expression"
    p[0] = "N(" + p[1] + ") " + COMPARE[p[2]] + " N(" + p[3] + ")"


def p_op(p):
    """add_op : ANNEX
              | INDEPENDENCE
       mul_op : MULTIPLY
              | SPLIT
              | BONUS
       math_op : SIMILARITY
               | DIFF
               | STATS
       comparison_op : SAME
                     | OPPOSE
                     | MOG
                     | MOGGED
                     | HTN
                     | LTN"""
    p[0] = p[1]


class TranslateError(Exception):
    pass


def p_error(tok):
    if tok is None:
        raise TranslateError("syntax error: the program ended too early (something is not closed)")
    raise TranslateError("syntax error at line " + str(tok.lineno) + ": unexpected " +
                         tok.type + " (" + str(tok.value) + ")")


# ---- turning the statement tuples into C ----

class Emitter:
    def __init__(self):
        self.functions = [] # the C text of every function
        self.prototypes = []
        self.globals = [] # names declared in main, they become global so functions see them too

    def block(self, stmts, depth, in_function):
        lines = []
        pad = "    " * depth
        for s in stmts:
            kind = s[0]
            if kind == "code":
                lines.append(pad + s[1])
            elif kind == "decl":
                start = "gang(0)" if s[2] == "SQUAD" else "num(0)"
                if in_function:
                    lines.append(pad + "V " + var(s[1]) + " = " + start + ";")
                else:
                    if s[1] not in self.globals:
                        self.globals.append(s[1])
                    lines.append(pad + var(s[1]) + " = " + start + ";")
            elif kind == "return":
                if in_function:
                    lines.append(pad + "return " + s[1] + ";")
                else:
                    # STEAL in main just stops the program
                    lines.append(pad + "(void)" + s[1] + ";")
                    lines.append(pad + "return 0;")
            elif kind == "if":
                lines.append(pad + "if (" + s[1] + ") {")
                lines += self.block(s[2], depth + 1, in_function)
                if s[3] is not None:
                    lines.append(pad + "} else {")
                    lines += self.block(s[3], depth + 1, in_function)
                lines.append(pad + "}")
            elif kind == "while":
                lines.append(pad + "while (" + s[1] + ") {")
                lines += self.block(s[2], depth + 1, in_function)
                lines.append(pad + "}")
            elif kind == "def":
                # C has no functions inside functions so every CREATE goes to the top
                self.function(s)
        return lines

    def function(self, s):
        _, name, params, body = s
        head = "static V " + fun(name) + "(" + (", ".join("V " + var(x) for x in params) or "void") + ")"
        self.prototypes.append(head + ";")
        lines = [head + " {"]
        lines += self.block(body, 1, True)
        # a function without STEAL gives back 0
        lines.append("    return num(0);")
        lines.append("}")
        self.functions.append("\n".join(lines))

    def program(self, stmts):
        main = self.block(stmts, 1, False)
        parts = [RUNTIME]
        if self.globals:
            parts.append("\n".join("static V " + var(g) + ";" for g in self.globals) + "\n")
        if self.prototypes:
            parts.append("\n".join(self.prototypes) + "\n")
        parts += [f + "\n" for f in self.functions]
        parts.append("int main(void) {\n" + "\n".join(main + ["    return 0;"]) + "\n}\n")
        return "\n".join(parts)


_parser = None


def get_parser():
    global _parser
    if _parser is None:
        module = sys.modules[__name__]
        _parser = yacc.yacc(module=module, start="program", write_tables=False, debug=False,
                            errorlog=yacc.NullLogger())
    return _parser


def translate(program_file):
    # gives back the C code, or raises TranslateError
    pif, st, lex_errors = scan(program_file, os.path.join(HERE, "tokens.txt"))
    if lex_errors:
        line_no, col, text, reason = lex_errors[0]
        raise TranslateError(str(len(lex_errors)) + " lexical error(s), first one at line " + str(line_no) +
                             ", column " + str(col) + ": " + text + " (" + reason + ")")
    stmts = get_parser().parse(lexer=PifLexer(pif, st))
    return Emitter().program(stmts)


def main():
    if len(sys.argv) < 2:
        print("usage: py -3.12 translator.py <program file> [output .c file]")
        return
    program_file = sys.argv[1]
    if len(sys.argv) > 2:
        out_file = sys.argv[2]
    else:
        name = os.path.splitext(os.path.basename(program_file))[0]
        out_file = os.path.join(HERE, "output", "yacc", name + ".c")
    try:
        code = translate(program_file)
    except TranslateError as e:
        print(program_file + ": " + str(e))
        sys.exit(1)
    os.makedirs(os.path.dirname(os.path.abspath(out_file)), exist_ok=True)
    with open(out_file, "w") as f:
        f.write(code)
    print(program_file + " -> " + out_file)


if __name__ == "__main__":
    main()
