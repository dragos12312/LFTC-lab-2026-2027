# lab 7 ll(1) parser, this is requirement 1
# reads a grammar from a file, computes FIRST and FOLLOW, builds the ll(1) table
# and parses a sequence with the stack algorithm from the seminar
# the output is the string of productions (leftmost derivation)
# usage: py -3.12 ll1.py <grammar file> <sequence file>
# parser.py (requirement 2) uses the same classes for the mini language

import os
import sys

EPS = "epsilon"
END = "$"


class Grammar:
    def __init__(self, productions):
        # productions is a list of (lhs, rhs list), epsilon is an empty rhs
        self.productions = productions
        self.start = productions[0][0]
        self.nonterminals = []
        for lhs, _ in productions:
            if lhs not in self.nonterminals:
                self.nonterminals.append(lhs)
        self.terminals = []
        for _, rhs in productions:
            for s in rhs:
                if s not in self.nonterminals and s not in self.terminals:
                    self.terminals.append(s)
        self.first = {}
        self.follow = {}
        self.compute_first()
        self.compute_follow()

    @staticmethod
    def read(file_name):
        # one production per line, a | b gives 2 productions, # is a comment
        productions = []
        with open(file_name) as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith("#"):
                    continue
                lhs, rhs = line.split("->")
                for alt in rhs.split("|"):
                    alt = alt.split()
                    if alt == [EPS]:
                        alt = []
                    productions.append((lhs.strip(), alt))
        return Grammar(productions)

    def is_nonterminal(self, s):
        return s in self.nonterminals

    def first_of(self, symbols):
        # FIRST of a string of symbols, has epsilon in it if all of them can be empty
        result = set()
        for s in symbols:
            if not self.is_nonterminal(s):
                result.add(s)
                return result
            result |= self.first[s] - {EPS}
            if EPS not in self.first[s]:
                return result
        result.add(EPS)
        return result

    def compute_first(self):
        # repeat until nothing changes anymore, fixed-point method
        for a in self.nonterminals:
            self.first[a] = set()
        changed = True
        while changed:
            changed = False
            for lhs, rhs in self.productions:
                new = self.first_of(rhs)
                if not new <= self.first[lhs]:
                    self.first[lhs] |= new
                    changed = True

    def compute_follow(self):
        #repeat until nothing changed
        for a in self.nonterminals:
            self.follow[a] = set()
        self.follow[self.start].add(END)
        changed = True
        while changed:
            changed = False
            for lhs, rhs in self.productions:
                for i, s in enumerate(rhs):
                    if not self.is_nonterminal(s):
                        continue
                    # whatever can come after s in this production
                    after = self.first_of(rhs[i + 1:])
                    new = after - {EPS}
                    if EPS in after:
                        new |= self.follow[lhs]
                    if not new <= self.follow[s]:
                        self.follow[s] |= new
                        changed = True

    def production_text(self, nr):
        lhs, rhs = self.productions[nr - 1]
        return lhs + " -> " + (" ".join(rhs) if rhs else EPS)


class ParseError(Exception):
    pass


class LL1Parser:
    def __init__(self, grammar):
        self.g = grammar
        self.table = {} # (nonterminal, terminal) -> production number
        self.conflicts = []
        self.build_table()

    def build_table(self):
        # for A -> alpha: put it at every terminal in FIRST(alpha)
        # and if alpha can be empty also at every terminal in FOLLOW(A)
        for nr, (lhs, rhs) in enumerate(self.g.productions, start=1):
            first = self.g.first_of(rhs)
            cols = first - {EPS}
            if EPS in first:
                cols |= self.g.follow[lhs]
            for a in cols:
                key = (lhs, a)
                if key in self.table and self.table[key] != nr:
                    self.conflicts.append((lhs, a, self.table[key], nr))
                else:
                    self.table[key] = nr

    def is_ll1(self):
        return not self.conflicts

    def parse(self, tokens):
        # tokens is a list of (terminal, value, line), value and line are just for errors and the tree
        # the stack has (symbol, node) so we can build the tree while parsing
        # every node is [symbol, father, value], the index in the list is the node number
        self.nodes = [[self.g.start, -1, None]]
        stack = [(END, -1), (self.g.start, 0)]
        used = []
        i = 0
        tokens = tokens + [(END, None, None)]
        while True:
            top, node = stack[-1]
            tok, value, line = tokens[i]
            if top == END and tok == END:
                break
            if not self.g.is_nonterminal(top):
                # terminal on top, has to be the same as the input
                if top != tok:
                    raise ParseError(self.error_text(tok, value, line, [top]))
                self.nodes[node][2] = value
                stack.pop()
                i += 1
                continue
            nr = self.table.get((top, tok))
            if nr is None:
                expected = sorted(a for (n, a) in self.table if n == top)
                raise ParseError(self.error_text(tok, value, line, expected))
            stack.pop()
            used.append(nr)
            rhs = self.g.productions[nr - 1][1]
            if not rhs:
                # epsilon still gets a leaf in the tree
                self.nodes.append([EPS, node, None])
                continue
            # make the children now (left to right), then push them backwards
            children = []
            for s in rhs:
                self.nodes.append([s, node, None])
                children.append(len(self.nodes) - 1)
            for s, child in reversed(list(zip(rhs, children))):
                stack.append((s, child))
        return used

    def error_text(self, tok, value, line, expected):
        where = "" if line is None else " at line " + str(line)
        if tok == END:
            got = "the end of the input"
        elif value is not None and value != tok:
            got = tok + " (" + str(value) + ")"
        else:
            got = tok
        return "syntax error" + where + ": got " + got + ", expected one of: " + ", ".join(expected)

    def tree_table(self):
        # father / sibling table, numbers start from 1 and 0 means there is none
        # right sibling = next node with the same father (children were added left to right)
        rows = []
        last_child = {}
        sibling = [0] * len(self.nodes)
        for idx, (sym, father, value) in enumerate(self.nodes):
            if father in last_child:
                sibling[last_child[father]] = idx + 1
            last_child[father] = idx
        for idx, (sym, father, value) in enumerate(self.nodes):
            rows.append((idx + 1, sym, value, father + 1, sibling[idx]))
        return rows

    def derivation_steps(self, used):
        # the sentential forms of the leftmost derivation, only useful for small inputs
        form = [self.g.start]
        steps = [" ".join(form)]
        for nr in used:
            lhs, rhs = self.g.productions[nr - 1]
            for k, s in enumerate(form):
                if self.g.is_nonterminal(s):
                    form = form[:k] + rhs + form[k + 1:]
                    break
            steps.append(" ".join(form) if form else EPS)
        return steps


def grammar_report(g, parser):
    # FIRST, FOLLOW and the table as text, gets written in the output files
    lines = ["productions:"]
    for nr in range(1, len(g.productions) + 1):
        lines.append(str(nr) + ". " + g.production_text(nr))
    lines.append("")
    lines.append("FIRST:")
    for a in g.nonterminals:
        lines.append("FIRST(" + a + ") = { " + ", ".join(sorted(g.first[a])) + " }")
    lines.append("")
    lines.append("FOLLOW:")
    for a in g.nonterminals:
        lines.append("FOLLOW(" + a + ") = { " + ", ".join(sorted(g.follow[a])) + " }")
    lines.append("")
    lines.append("ll(1) table (only the cells that are not empty, the rest are errors):")
    for a in g.nonterminals:
        for t in sorted(t for (n, t) in parser.table if n == a):
            lines.append("M[" + a + ", " + t + "] = " + str(parser.table[(a, t)]))
    lines.append("for a terminal on the stack: M[a, a] = pop, M[$, $] = accept")
    lines.append("")
    if parser.is_ll1():
        lines.append("no conflicts, the grammar is ll(1)")
    else:
        lines.append("CONFLICTS, the grammar is not ll(1):")
        for a, t, p1, p2 in parser.conflicts:
            lines.append("M[" + a + ", " + t + "] has both " + str(p1) + " and " + str(p2))
    return "\n".join(lines) + "\n"


def tree_text(rows):
    lines = ["index | info | father | right sibling"]
    for idx, sym, value, father, sib in rows:
        info = sym if value is None or value == sym else sym + " (" + str(value) + ")"
        lines.append(str(idx) + " | " + info + " | " + str(father) + " | " + str(sib))
    return "\n".join(lines) + "\n"


def main():
    if len(sys.argv) < 3:
        print("usage: py -3.12 ll1.py <grammar file> <sequence file>")
        return
    grammar_file, seq_file = sys.argv[1], sys.argv[2]
    g = Grammar.read(grammar_file)
    parser = LL1Parser(g)

    out_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "output")
    os.makedirs(out_dir, exist_ok=True)
    name = os.path.splitext(os.path.basename(seq_file))[0]
    out_file = os.path.join(out_dir, name + "_productions.txt")

    report = grammar_report(g, parser)
    if not parser.is_ll1():
        print(grammar_file + " is not ll(1), cant parse with it:")
        for a, t, p1, p2 in parser.conflicts:
            print("  M[" + a + ", " + t + "] has both " + str(p1) + " and " + str(p2))
        with open(out_file, "w") as f:
            f.write(report)
        return

    # the sequence is just terminals separated by spaces (can be on more lines)
    with open(seq_file) as f:
        seq = f.read().split()
    tokens = [(s, s, None) for s in seq]

    with open(out_file, "w") as f:
        f.write("sequence: " + " ".join(seq) + "\n\n")
        try:
            used = parser.parse(tokens)
        except ParseError as e:
            print(seq_file + ": " + str(e))
            f.write("sequence not accepted\n" + str(e) + "\n\n" + report)
            return
        f.write("sequence accepted\n")
        f.write("string of productions: " + " ".join(str(nr) for nr in used) + "\n\n")
        f.write("derivation (leftmost):\n")
        f.write("\n=> ".join(parser.derivation_steps(used)) + "\n\n")
        f.write("parse tree:\n" + tree_text(parser.tree_table()) + "\n")
        f.write(report)

    print(seq_file + ": sequence accepted")
    print("string of productions: " + " ".join(str(nr) for nr in used))
    print("written to " + out_file)


if __name__ == "__main__":
    main()
