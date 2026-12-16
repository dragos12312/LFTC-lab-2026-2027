# lab 8 requirement 2, checks the C code that genai wrote
# for every .c file in the folder:
# 1. compile it with all the warnings on (-Wall -Wextra -pedantic), the warnings go in the report
# 2. compile it normally and run all the tests from tests/tests.txt for that program,
#    the output, the error message and the exit code must be the same as in tests/expected
# 3. compile it again with the sanitizers (address + undefined behaviour) and run the tests again,
#    this catches stuff like int overflow or reading outside an array even when the output looks ok
#    (on windows with mingw the sanitizers dont exist, then this step is just skipped)
# usage: py -3.12 validate.py [folder with .c files, default genai]
# the report goes in output/validation_<folder>.txt

import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = ".exe" if os.name == "nt" else ""
SANITIZER_LINE = re.compile(r"(\.c:\d+:\d+: runtime error)|(ERROR: AddressSanitizer)|(ERROR: LeakSanitizer)")


def read_tests():
    # gives a list of (name, program, input)
    tests = []
    with open(os.path.join(HERE, "tests", "tests.txt")) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            name, program, given = [x.strip() for x in line.split("|")]
            tests.append((name, program, given))
    return tests


def read_expected(name):
    with open(os.path.join(HERE, "tests", "expected", name + ".txt")) as f:
        text = f.read()
    out, rest = text.split("--- stderr\n")
    err, code = rest.split("--- exit code: ")
    return out, err, int(code.strip())


def compile_c(c_file, exe, flags):
    r = subprocess.run(["gcc"] + flags + [c_file, "-o", exe], capture_output=True, text=True)
    return r.returncode == 0, r.stderr


def run(exe, given):
    env = dict(os.environ)
    # leaks dont matter for us, the programs end right after anyway
    env["ASAN_OPTIONS"] = "detect_leaks=0"
    r = subprocess.run([exe], input=given + "\n", capture_output=True, text=True, timeout=60, env=env)
    return r.stdout, r.stderr, r.returncode


def check(exe, name, given):
    # gives back a list of problems for this test (empty means its ok)
    problems = []
    out, err, code = run(exe, given)
    exp_out, exp_err, exp_code = read_expected(name)
    sanitizer = [l for l in err.splitlines() if SANITIZER_LINE.search(l)]
    if sanitizer:
        problems.append("sanitizer: " + sanitizer[0].split("runtime error: ")[-1].strip())
        # the sanitizer lines are not part of the program output so we take them out before comparing
        err = "\n".join(l for l in err.splitlines() if not SANITIZER_LINE.search(l) and l.strip())
        err = err + "\n" if err else ""
    if out != exp_out:
        a, b = out.splitlines(), exp_out.splitlines()
        for i in range(max(len(a), len(b))):
            got = a[i] if i < len(a) else "(nothing)"
            want = b[i] if i < len(b) else "(nothing)"
            if got != want:
                problems.append("output line " + str(i + 1) + ": got '" + got + "', expected '" + want + "'")
                break
    if err != exp_err:
        problems.append("stderr: got '" + err.strip() + "', expected '" + exp_err.strip() + "'")
    if code != exp_code:
        problems.append("exit code: got " + str(code) + ", expected " + str(exp_code))
    return problems


def main():
    folder = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "genai")
    folder = os.path.abspath(folder)
    tests = read_tests()
    tmp = tempfile.mkdtemp()
    report = []
    total_ok = total = 0

    # first see if this gcc can do sanitizers at all
    probe = os.path.join(tmp, "probe.c")
    with open(probe, "w") as f:
        f.write("int main(void) { return 0; }\n")
    can_sanitize, _ = compile_c(probe, os.path.join(tmp, "probe" + EXE), ["-fsanitize=address,undefined"])
    if not can_sanitize:
        report.append("note: this gcc cant use -fsanitize, so the sanitizer runs are skipped\n")

    for c_name in sorted(os.listdir(folder)):
        if not c_name.endswith(".c"):
            continue
        program = c_name[:-2] + ".txt"
        c_file = os.path.join(folder, c_name)
        mine = [t for t in tests if t[1] == program]
        report.append("=== " + c_name + " (" + str(len(mine)) + " tests)")

        ok, warnings = compile_c(c_file, os.path.join(tmp, "strict.o"),
                                 ["-std=c11", "-Wall", "-Wextra", "-pedantic", "-c"])
        warning_lines = [l for l in warnings.splitlines() if "warning:" in l or "error:" in l]
        if not ok:
            report.append("does NOT compile:")
        report.append("warnings with -Wall -Wextra -pedantic: " + str(len(warning_lines)))
        for l in warning_lines:
            report.append("  " + l.split(c_name + ":")[-1].strip())
        if not ok:
            report.append("")
            continue

        builds = [("normal", ["-std=c11", "-O2"])]
        if can_sanitize:
            builds.append(("sanitizers", ["-std=c11", "-g", "-fsanitize=address,undefined"]))
        for label, flags in builds:
            exe = os.path.join(tmp, c_name[:-2] + "_" + label + EXE)
            compile_c(c_file, exe, flags)
            for name, _, given in mine:
                problems = check(exe, name, given)
                total += 1
                if not problems:
                    total_ok += 1
                    report.append("  [" + label + "] " + name + ": ok")
                else:
                    report.append("  [" + label + "] " + name + ": FAIL")
                    for pr in problems:
                        report.append("      " + pr)
        report.append("")

    report.append("passed " + str(total_ok) + " of " + str(total) + " test runs")
    text = "\n".join(report) + "\n"
    print(text)
    out_dir = os.path.join(HERE, "output")
    os.makedirs(out_dir, exist_ok=True)
    with open(os.path.join(out_dir, "validation_" + os.path.basename(folder) + ".txt"), "w") as f:
        f.write(text)


if __name__ == "__main__":
    main()
