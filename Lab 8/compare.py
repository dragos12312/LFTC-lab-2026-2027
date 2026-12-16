# lab 8 requirement 3, compares the genai C with the C from the yacc translator
# for every program:
# - syntactic: lines of code, how similar the two texts are, and a diff file
# - behavioral: compile both, run both with the same input, the output has to be the same
# - time: how long gcc takes (-O0 and -O2) and how long the programs run (best of 3 runs)
# the big ones take a few minutes because gcc -O2 is slow on the yacc files
# the small programs use the inputs from tests/tests.txt, the big ones get the number of rounds
# usage: py -3.12 compare.py [blocks of the big programs, default 100 1000 2000] [-rounds N]
# example: py -3.12 compare.py 100 1000 -rounds 5000
# writes output/comparison.txt and output/diff_<program>.txt

import difflib
import os
import re
import subprocess
import sys
import tempfile
import time

import gen_big
from translator import translate
from validate import read_tests

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = ".exe" if os.name == "nt" else ""
SMALL = ["p1", "p2", "t_ops", "t_runtime"]
REPEAT = 3


def code_lines(text):
    # lines that are not empty and not only a comment, comments are taken out first
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return [l.strip() for l in text.splitlines() if l.strip()]


def count_functions(text):
    # a line that starts a function definition, good enough for the code we have here
    return len(re.findall(r"(?m)^[A-Za-z].*\)\s*\{\s*$", text))


def gcc(c_file, exe, opt):
    start = time.perf_counter()
    r = subprocess.run(["gcc", "-std=c11", opt, "-w", c_file, "-o", exe], capture_output=True, text=True)
    took = time.perf_counter() - start
    if r.returncode != 0:
        raise RuntimeError("gcc failed on " + c_file + ":\n" + r.stderr)
    return took


def run(exe, given):
    start = time.perf_counter()
    r = subprocess.run([exe], input=given + "\n", capture_output=True, text=True, timeout=600)
    return r.stdout, r.stderr, r.returncode, time.perf_counter() - start


def best_run(exe, given):
    results = [run(exe, given) for _ in range(REPEAT)]
    out, err, code, _ = results[0]
    return out, err, code, min(r[3] for r in results)


def same_behaviour(a, b):
    # a and b are (stdout, stderr, exit code, ...)
    if a[:3] == b[:3]:
        return "same"
    if a[0] != b[0]:
        x, y = a[0].splitlines(), b[0].splitlines()
        for i in range(max(len(x), len(y))):
            if i >= len(x) or i >= len(y) or x[i] != y[i]:
                return ("DIFFERENT at output line " + str(i + 1) + ": genai '" + (x[i] if i < len(x) else "") +
                        "', yacc '" + (y[i] if i < len(y) else "") + "'")
    if a[1] != b[1]:
        return "DIFFERENT stderr: genai '" + a[1].strip() + "', yacc '" + b[1].strip() + "'"
    return "DIFFERENT exit code: genai " + str(a[2]) + ", yacc " + str(b[2])


def ms(seconds):
    return str(round(seconds * 1000)) + " ms"


def main():
    args = sys.argv[1:]
    rounds = "20000"
    if "-rounds" in args:
        i = args.index("-rounds")
        rounds = args[i + 1]
        del args[i:i + 2]
    sizes = [int(a) for a in args] or [100, 1000, 2000]

    tmp = tempfile.mkdtemp()
    out_dir = os.path.join(HERE, "output")
    os.makedirs(os.path.join(out_dir, "yacc"), exist_ok=True)
    tests = read_tests()
    report = []

    # make the big programs and the genai C for them
    for n in sizes:
        dsl, c = gen_big.make(n)
        with open(os.path.join(HERE, "programs", "big_" + str(n) + ".txt"), "w") as f:
            f.write(dsl)
        with open(os.path.join(HERE, "genai", "big_" + str(n) + ".c"), "w") as f:
            f.write(c)

    programs = SMALL + ["big_" + str(n) for n in sizes]
    summary = []

    for name in programs:
        program_file = os.path.join(HERE, "programs", name + ".txt")
        genai_c = os.path.join(HERE, "genai", name + ".c")
        yacc_c = os.path.join(out_dir, "yacc", name + ".c")
        with open(yacc_c, "w") as f:
            f.write(translate(program_file))
        with open(genai_c) as f:
            g_text = f.read()
        with open(yacc_c) as f:
            y_text = f.read()
        with open(program_file) as f:
            dsl_lines = len([l for l in f if l.strip()])

        report.append("=== " + name + " (" + str(dsl_lines) + " lines in the mini language)")

        # syntactic part
        g_lines, y_lines = code_lines(g_text), code_lines(y_text)
        report.append("lines of code (no empty lines, no comments): genai " + str(len(g_lines)) +
                      ", yacc " + str(len(y_lines)))
        report.append("functions: genai " + str(count_functions(g_text)) + ", yacc " + str(count_functions(y_text)))
        report.append("file size: genai " + str(len(g_text)) + " bytes, yacc " + str(len(y_text)) + " bytes")
        if name in SMALL:
            # difflib is slow on the big files so only the small ones get the text comparison
            ratio = difflib.SequenceMatcher(None, g_lines, y_lines, autojunk=False).ratio()
            report.append("identical lines (after removing spaces and comments): " +
                          str(round(ratio * 100, 1)) + "%")
            diff = difflib.unified_diff(g_text.splitlines(), y_text.splitlines(),
                                        "genai/" + name + ".c", "output/yacc/" + name + ".c", lineterm="")
            with open(os.path.join(out_dir, "diff_" + name + ".txt"), "w") as f:
                f.write("\n".join(diff) + "\n")

        # compile both with -O0 and -O2, with the time
        # the big files take long to compile so they are compiled only once
        times = 1 if dsl_lines > 5000 else REPEAT
        exes = {}
        compile_times = {}
        for opt in ("-O0", "-O2"):
            for who, c_file in (("genai", genai_c), ("yacc", yacc_c)):
                exe = os.path.join(tmp, name + "_" + who + opt + EXE)
                compile_times[who, opt] = min(gcc(c_file, exe, opt) for _ in range(times))
                exes[who, opt] = exe
            report.append("compile time " + opt + ": genai " + ms(compile_times["genai", opt]) +
                          ", yacc " + ms(compile_times["yacc", opt]))
        report.append("executable size (-O2): genai " + str(os.path.getsize(exes["genai", "-O2"])) +
                      " bytes, yacc " + str(os.path.getsize(exes["yacc", "-O2"])) + " bytes")

        # behaviour and run time, with both builds
        if name in SMALL:
            inputs = [(t[0], t[2]) for t in tests if t[1] == name + ".txt"]
        else:
            inputs = [("rounds " + rounds, rounds)]
        for label, given in inputs:
            for opt in ("-O0", "-O2"):
                g = best_run(exes["genai", opt], given)
                y = best_run(exes["yacc", opt], given)
                verdict = same_behaviour(g, y)
                report.append("run " + label + " " + opt + ": " + verdict +
                              " (genai " + ms(g[3]) + ", yacc " + ms(y[3]) + ")")
                if name not in SMALL:
                    summary.append((name, opt, dsl_lines, len(g_lines), len(y_lines),
                                    compile_times["genai", opt], compile_times["yacc", opt], g[3], y[3], verdict))
        report.append("")

    # a small table at the end for the big programs
    if summary:
        report.append("=== summary of the big programs (rounds " + rounds + ")")
        for name, opt, dsl_lines, gl, yl, gc, yc, gr, yr, verdict in summary:
            report.append(name + " " + opt + ": " + str(dsl_lines) + " lines in, LOC genai " + str(gl) + " / yacc " + str(yl) +
                          ", compile genai " + ms(gc) + " / yacc " + ms(yc) +
                          " (x" + str(round(yc / gc, 1)) + "), run genai " + ms(gr) + " / yacc " + ms(yr) +
                          " (x" + str(round(yr / gr, 1)) + "), output " + verdict)
        report.append("(x is yacc time divided by genai time)")

    text = "\n".join(report) + "\n"
    print(text)
    with open(os.path.join(out_dir, "comparison.txt"), "w") as f:
        f.write(text)


if __name__ == "__main__":
    main()
