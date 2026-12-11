# lab 7 parser for the mini language, this is requirement 2
# 1. the lab 5 scanner reads the program and makes the PIF and ST (same files as before)
# 2. the PIF becomes the input sequence for the ll(1) parser from ll1.py
# 3. the output is the parse tree as a father / sibling table (and the string of productions too)
# usage: py -3.12 parser.py <program file> [grammar file]

import os
import sys

from ll1 import Grammar, LL1Parser, ParseError, grammar_report, tree_text
from scanner import scan, write_outputs

HERE = os.path.dirname(os.path.abspath(__file__))


def pif_to_tokens(pif, st):
    # id and const become identifier and constant, the rest is the reserved word itself
    # the value is taken from the ST so the tree shows the real name or number
    tokens = []
    for tok, code, pos, line in pif:
        if code == 0:
            tokens.append(("identifier", st.get(pos), line))
        elif code == 1:
            tokens.append(("constant", st.get(pos), line))
        else:
            tokens.append((tok, tok, line))
    return tokens


def main():
    if len(sys.argv) < 2:
        print("usage: py -3.12 parser.py <program file> [grammar file]")
        return
    program_file = sys.argv[1]
    grammar_file = sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, "grammar.txt")
    tokens_file = os.path.join(HERE, "tokens.txt")

    g = Grammar.read(grammar_file)
    parser = LL1Parser(g)

    # scanning first, same as lab 5
    pif, st, lex_errors = scan(program_file, tokens_file)
    out_dir, name = write_outputs(program_file, pif, st, lex_errors)
    tree_file = os.path.join(out_dir, name + "_tree.txt")

    # the grammar info is the same for every program so it goes in its own file
    with open(os.path.join(out_dir, "grammar_ll1_table.txt"), "w") as f:
        f.write(grammar_report(g, parser))

    if not parser.is_ll1():
        print(grammar_file + " is not ll(1), see output/grammar_ll1_table.txt for the conflicts")
        return

    if lex_errors:
        print(program_file + ": " + str(len(lex_errors)) + " lexical error(s), not parsing it")
        for line_no, col, text, reason in lex_errors:
            print("  line " + str(line_no) + ", column " + str(col) + ": " + text + " (" + reason + ")")
        with open(tree_file, "w") as f:
            f.write("not parsed, the program has lexical errors (see " + name + "_errors.txt)\n")
        return

    try:
        used = parser.parse(pif_to_tokens(pif, st))
    except ParseError as e:
        print(program_file + ": " + str(e))
        with open(tree_file, "w") as f:
            f.write(str(e) + "\n")
        return

    rows = parser.tree_table()
    with open(tree_file, "w") as f:
        f.write("program is syntactically correct\n")
        f.write("string of productions (leftmost derivation, " + str(len(used)) + " steps):\n")
        f.write(" ".join(str(nr) for nr in used) + "\n\n")
        f.write("parse tree (" + str(len(rows)) + " nodes), 0 means no father / no sibling:\n")
        f.write(tree_text(rows))

    print(program_file + ": syntactically correct, " + str(len(used)) + " productions, " +
          str(len(rows)) + " nodes in the tree")
    print("written to " + tree_file)


if __name__ == "__main__":
    main()
