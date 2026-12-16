lab 8 - what i did and how to run it

the task: use genai to translate programs from our mini language to C (r1), check the C it gave (r2),
and compare it with what the yacc version gives (r3). the doc for all 3 is documentation.txt

the yacc side: translator.py is the lab 6 ply parser with actions on every rule, so it writes C now
instead of just the string of productions. same scanner, same grammar.

files:
documentation.txt - the doc (prompts, validation + bug report, comparison with yacc)
genai/ - the C code from genai (p1.c, p2.c, t_ops.c, t_runtime.c, the big_N.c files get made by gen_big.py)
translator.py - mini language -> C with yacc (ply)
validate.py - r2, compiles the genai C with all warnings, runs the tests, runs them again with sanitizers
compare.py - r3, translates with yacc, compiles + runs both, compares output, time and lines of code
gen_big.py - makes the very big programs (and fills in the genai translation of them)
programs/ - the mini language programs: p1, p2 from before, t_ops (all the operators), t_runtime (errors)
tests/tests.txt - the test inputs, tests/expected - what every test should print
scanner.py, fa.py, rg.py, transform.py, symbol_table.py/.c, classes.txt, identifier_fa.txt, constant_rg.txt, tokens.txt - scanner from lab 5
ply/ - yacc for python, same as lab 6
output/ - the results (yacc C files, validation reports, comparison.txt, diff files)

how to run (cmd in the L8 folder, gcc has to be in the path):
py -3.12 translator.py programs\p2.txt
  writes output\yacc\p2.c
py -3.12 validate.py
  checks everything in genai\, report in output\validation_genai.txt
  on windows the sanitizer part is skipped (mingw gcc doesnt have them), the report says so
  py -3.12 validate.py output\yacc checks the yacc C files the same way
py -3.12 compare.py
  does the whole comparison, big programs with 100, 1000 and 2000 blocks, takes around 5-10 minutes (gcc -O2 on the big yacc files is slow)
  faster version: py -3.12 compare.py 100 500 -rounds 5000
  results in output\comparison.txt

to try one by hand:
gcc genai\p2.c -o p2_genai.exe
echo 4 6 8 10 3 | p2_genai.exe
