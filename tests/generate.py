#!/usr/bin/env python3
"""Regenerates fixtures/ and expected/ for the CS-218 text editor tests."""
import json, os
D = os.path.dirname(os.path.abspath(__file__))
F, E = os.path.join(D, "fixtures"), os.path.join(D, "expected")

fixtures = {
 "empty.txt": "",
 "single_line.txt": "Hello, world!",                       # no trailing newline
 "three_lines.txt": "first line\nsecond line\nthird line\n",
 "no_trailing_newline.txt": "alpha\nbeta\ngamma",
 "blank_lines.txt": "\n\nstart\n\n\nend\n\n",
 "whitespace.txt": "   leading spaces\ntrailing spaces   \n\ttabbed\tinside\t\n",
 "overlap.txt": "aaaa\naaa\nabababab\n",
 "case_mixed.txt": "Apple apple APPLE aPpLe\npineapple Apple\n",
 "multi_paragraph.txt": (
   "The quick brown fox jumps over the lazy dog.\n"
   "The dog did not mind; the fox was quick.\n"
   "\n"
   "Data structures organise data. The right structure makes the\n"
   "algorithm simple, and the wrong one makes it slow.\n"
   "\n"
   "A stack is last-in, first-out. A queue is first-in, first-out.\n"
   "The undo feature of an editor is a classic use of a stack.\n"
   "\n"
   "Gap buffers, ropes, and linked lists of lines are all used by\n"
   "real editors. The the the repeated word is deliberate.\n"
   "Final line: the end.\n"),
 "special_chars.txt": 'Symbols: !@#$%^&*()_+-={}[]|\\:";\'<>?,./~`\nPercent %s %d %n and braces {0} {}\nQuote "inside" and \'single\'\n',
 "unicode.txt": "caf\u00e9 na\u00efve \u2014 \u65e5\u672c\u8a9e \U0001F600\nsecond line\n",
 "long_line.txt": ("x" * 4999) + "Y\nshort\n",
 "search_edges.txt": "ab\nab ab\nabab\nxabx\n",
}
for n, c in fixtures.items():
    with open(os.path.join(F, n), "w", encoding="utf-8", newline="") as f: f.write(c)
# CRLF + large files
with open(os.path.join(F, "crlf.txt"), "w", newline="") as f: f.write("line one\r\nline two\r\nline three\r\n")
with open(os.path.join(F, "large_10k_lines.txt"), "w") as f:
    for i in range(1, 10001): f.write(f"Line {i:05d}: the quick brown fox {i % 97}\n")
with open(os.path.join(F, "large_one_line_200k.txt"), "w") as f: f.write("ab" * 100000 + "\n")

def lines(name):
    with open(os.path.join(F, name), encoding="utf-8", newline="") as f: s = f.read()
    return s.split("\n")[:-1] if s.endswith("\n") else s.split("\n")

def find_all(ls, q, overlap=True, ci=False):
    out = []
    for i, l in enumerate(ls, 1):
        h, n = (l.lower(), q.lower()) if ci else (l, q)
        p = 0
        while True:
            p = h.find(n, p)
            if p < 0: break
            out.append([i, p + 1])               # 1-based line, 1-based column
            p += 1 if overlap else len(n)
    return out

searches = [
 ("overlap.txt", "aa"), ("overlap.txt", "aaa"), ("overlap.txt", "aba"), ("overlap.txt", "zzz"),
 ("search_edges.txt", "ab"), ("search_edges.txt", "abab"), ("search_edges.txt", "x"),
 ("multi_paragraph.txt", "the"), ("multi_paragraph.txt", "The"), ("multi_paragraph.txt", "stack"),
 ("multi_paragraph.txt", "the the"), ("case_mixed.txt", "apple"), ("case_mixed.txt", "Apple"),
 ("three_lines.txt", " "), ("single_line.txt", "world"), ("long_line.txt", "Y"),
 ("large_10k_lines.txt", "Line 10000"), ("large_10k_lines.txt", "fox 96"),
]
exp = {"_note": "positions are [line, column], both 1-based. 'overlapping' counts every start index; "
                "'non_overlapping' skips past each match. Case-sensitive unless stated.", "searches": []}
for f, q in searches:
    ls = lines(f); o = find_all(ls, q, True); n = find_all(ls, q, False)
    entry = {"file": f, "query": q, "overlapping_count": len(o), "non_overlapping_count": len(n)}
    if len(o) <= 40: entry["overlapping_positions"] = o; entry["non_overlapping_positions"] = n
    exp["searches"].append(entry)
exp["case_insensitive"] = [{"file": "case_mixed.txt", "query": "apple", "count": len(find_all(lines("case_mixed.txt"), "apple", False, True))}]

stats = {}
for n in sorted(os.listdir(F)):
    ls = lines(n); raw = open(os.path.join(F, n), "rb").read()
    stats[n] = {"lines": len(ls) if raw else 0, "bytes": len(raw), "chars_utf8": len(raw.decode("utf-8")),
                "ends_with_newline": raw.endswith(b"\n"), "crlf": b"\r\n" in raw}
exp["file_stats"] = stats
json.dump(exp, open(os.path.join(E, "expected_search_and_stats.json"), "w"), indent=1, ensure_ascii=False)

def w(name, text): open(os.path.join(E, name), "w", encoding="utf-8", newline="").write(text)
def read(name): return open(os.path.join(F, name), encoding="utf-8", newline="").read()
# Expected documents after specific edits (all other edits are verified by in-editor display)
w("replace_all_the_to_THE_multi_paragraph.txt", read("multi_paragraph.txt").replace("the", "THE"))
w("replace_all_aa_to_X_overlap.txt", read("overlap.txt").replace("aa", "X"))     # non-overlapping, left to right
w("replace_all_ab_to_empty_search_edges.txt", read("search_edges.txt").replace("ab", ""))
w("delete_line2_three_lines.txt", "first line\nthird line\n")
w("delete_lines1to2_three_lines.txt", "third line\n")
w("insert_line_at_2_three_lines.txt", "first line\nINSERTED\nsecond line\nthird line\n")
w("insert_text_col7_single_line.txt", "Hello, big world!")  # "Hello, " + "big " + "world!"
w("delete_range_col1_5_single_line.txt", ", world!")                                     # remove "Hello"
w("replace_first_The_to_A_multi_paragraph.txt", read("multi_paragraph.txt").replace("The", "A", 1))
w("replace_2nd_the_to_HASH_multi_paragraph.txt", (lambda s: s[:(i:=s.find("the", s.find("the")+1))] + "###" + s[i+3:])(read("multi_paragraph.txt")))
w("empty_after_delete_all_three_lines.txt", "")
print("ok", len(os.listdir(F)), "fixtures,", len(os.listdir(E)), "expected")
