# CS-218 Text Editor – Test Cases

Fixtures are in `fixtures/`, expected saved results in `expected/`.
Search counts/positions and file stats are in `expected/expected_search_and_stats.json`
(positions are 1-based `[line, column]`; both overlapping and non-overlapping counts are given,
so use whichever convention your report states and be consistent).
Run `python3 generate.py` to regenerate everything. After each edit test, save the file under a
new name and run `./check.sh saved.txt expected/<file>`.

Command wording below is generic; map it onto your editor's menu/commands.

## 1. File operations
| ID | Steps | Expected |
|----|-------|----------|
| F1 | New document | Empty doc, 0 lines, 0 chars |
| F2 | Open `three_lines.txt` | 3 lines shown in order |
| F3 | Open `empty.txt` | Opens OK, 0 lines, no crash |
| F4 | Open `single_line.txt` (no trailing newline) | 1 line; save as copy → `cmp` identical to original or only differs by trailing newline (document your choice) |
| F5 | Open `no_trailing_newline.txt`, save as new name | 3 lines preserved |
| F6 | Open `does_not_exist.txt` | Clear error, editor keeps running, prior doc unchanged |
| F7 | Open `blank_lines.txt`, save as | Blank lines preserved (7 lines incl. blanks per stats JSON) |
| F8 | Open `crlf.txt` | Displays 3 clean lines (no stray `\r`) or documents CRLF handling |
| F9 | Open `unicode.txt`, save as | Bytes identical (or documented limitation) |
| F10 | Open `special_chars.txt`, display | `%s %d %n {}` shown literally (no format-string bug) |
| F11 | Open file, edit, "Save" | Original file overwritten; reopen shows edits |
| F12 | Open A, then open B without saving | Defined behavior (prompt or discard); no leak/crash |
| F13 | Save as to an invalid path (e.g. `/no/such/dir/x.txt`) | Error message, document intact |
| F14 | Open `whitespace.txt`, save as | Leading/trailing spaces and tabs preserved (`check.sh` vs original) |

## 2. Display / info
| ID | Steps | Expected |
|----|-------|----------|
| D1 | Display `multi_paragraph.txt` | 12 lines, blank lines shown as empty |
| D2 | Info on `multi_paragraph.txt` | Line/char counts match `file_stats` in JSON |
| D3 | Display empty doc | Friendly "empty" message, no crash |
| D4 | Display `long_line.txt` | 5000-char line shown fully, not truncated or overflowed |
| D5 | Display line N / range where N > line count | Error, no crash |

## 3. Insert
| ID | Steps | Expected |
|----|-------|----------|
| I1 | `single_line.txt`: insert `big ` at line 1 col 8 | `Hello, big world!` → `expected/insert_text_col7_single_line.txt` |
| I2 | Insert at col 1 (start) | Text prepended |
| I3 | Insert at end of line (col = len+1) | Text appended |
| I4 | Insert at col = len+2 or col 0 / negative | Rejected with error |
| I5 | `three_lines.txt`: insert new line `INSERTED` at line 2 | → `expected/insert_line_at_2_three_lines.txt` |
| I6 | Insert line at position 1 and at last+1 | Becomes first / last line |
| I7 | Insert line at last+2 | Error |
| I8 | Insert into empty doc | Doc has 1 line |
| I9 | Insert text containing `\n` | Splits into lines or rejected (document behavior) |
| I10 | Insert empty string | No change or error; no crash |

## 4. Delete
| ID | Steps | Expected |
|----|-------|----------|
| X1 | `single_line.txt`: delete chars col 1–5 | → `expected/delete_range_col1_5_single_line.txt` (`, world!`) |
| X2 | Delete single char at col 1 / last col | Correct char removed |
| X3 | Delete char at col > len | Error |
| X4 | Delete a word (`three_lines.txt`, word "second") | `second` removed, no crash |
| X5 | `three_lines.txt`: delete line 2 | → `expected/delete_line2_three_lines.txt` |
| X6 | `three_lines.txt`: delete lines 1–2 | → `expected/delete_lines1to2_three_lines.txt` |
| X7 | Delete all lines 1–3 | → `expected/empty_after_delete_all_three_lines.txt`; further delete → "empty document" error |
| X8 | Delete range with start > end, or end > last | Error / clamped (document) |
| X9 | Delete line 0 or negative | Error |
| X10 | Delete on empty doc | Error, no crash |

## 5. Search (see JSON for counts/positions)
| ID | File / query | Expected |
|----|--------------|----------|
| S1 | `overlap.txt` / `aa` | 5 overlapping, 3 non-overlapping |
| S2 | `overlap.txt` / `aaa` | 3 / 2 |
| S3 | `overlap.txt` / `aba` | 3 / 2 (overlapping in `abababab`) |
| S4 | `overlap.txt` / `zzz` | Not found, reported cleanly |
| S5 | `search_edges.txt` / `abab` | 1 match (line 3, col 1) |
| S6 | `multi_paragraph.txt` / `the` vs `The` | 7 vs 5 (case-sensitive); matches inside words count |
| S7 | `multi_paragraph.txt` / `the the` | 1 |
| S8 | `case_mixed.txt` / `apple` | Case-sensitive: 2; case-insensitive (if implemented): see JSON |
| S9 | Any file / empty string | Error "empty search string" |
| S10 | `three_lines.txt` / single space | 3 matches |
| S11 | Search longer than any line | Not found, no crash |
| S12 | Search on empty doc | "Empty document" message |
| S13 | `long_line.txt` / `Y` | Line 1, col 5000 |
| S14 | `large_10k_lines.txt` / `Line 10000` | Line 10000, col 1 |
| S15 | `large_10k_lines.txt` / `fox 96` | 103 matches |
| S16 | Pattern with leading/trailing space | Space significant |

## 6. Replace
| ID | Steps | Expected |
|----|-------|----------|
| R1 | `multi_paragraph.txt`: replace all `the` → `THE` | → `expected/replace_all_the_to_THE_multi_paragraph.txt` |
| R2 | Replace first occurrence of `The` → `A` | → `expected/replace_first_The_to_A_multi_paragraph.txt` |
| R3 | Replace 2nd occurrence of `the` → `###` | → `expected/replace_2nd_the_to_HASH_multi_paragraph.txt` |
| R4 | Replace occurrence #99 (doesn't exist) | Error, doc unchanged |
| R5 | `overlap.txt`: replace all `aa` → `X` | → `expected/replace_all_aa_to_X_overlap.txt` (non-overlapping, left to right) |
| R6 | `search_edges.txt`: replace all `ab` → empty | → `expected/replace_all_ab_to_empty_search_edges.txt` |
| R7 | Replace `a` → `aa` (replacement contains the search) | Terminates; each original match replaced once (no infinite loop) |
| R8 | Replace with empty search string | Error |
| R9 | Replace text not present | "0 replacements", doc unchanged, nothing pushed to undo |
| R10 | Replacement longer/shorter than match | Line lengths adjust correctly |

## 7. Undo (stack)
| ID | Steps | Expected |
|----|-------|----------|
| U1 | Insert text → undo | Original restored |
| U2 | Delete char/range/line → undo | Restored at same position |
| U3 | Replace one → undo | Restored |
| U4 | Replace all (7 matches) → undo | **One** undo restores all 7 (or document otherwise) |
| U5 | 5 different edits, undo 5 times | Reverse order, original document exactly (`check.sh` vs fixture) |
| U6 | Undo with empty stack | "Nothing to undo", no crash |
| U7 | Undo after save | Still works (or documented) |
| U8 | Undo after opening a new file | Stack cleared or per-document |
| U9 | 1000 edits then undo all (stack growth/limit) | No crash; if capped, oldest dropped silently or reported |
| U10 | Failed/invalid edit (e.g. I4) then undo | Failed edit must not have been pushed |
| U11 | Delete line, insert line, undo, undo | Both reverted in order |

## 8. Robustness / input handling
| ID | Steps | Expected |
|----|-------|----------|
| E1 | Non-numeric where number expected (`abc`) | Error, re-prompt, no infinite loop |
| E2 | Out-of-range menu choice | Error |
| E3 | Empty input line / EOF (Ctrl-D) | Handled gracefully |
| E4 | Very long input line (10k chars) | No overflow/crash |
| E5 | Operate on empty doc: delete, replace, search, undo | Friendly errors |
| E6 | Exit with unsaved changes | Warns or documented behavior |

## 9. Performance (for the complexity section of the report)
| ID | Steps | Record |
|----|-------|--------|
| P1 | Open `large_10k_lines.txt`, time load | ms |
| P2 | Insert/delete line at start, middle, end | ms for each (shows linked-list/array trade-offs) |
| P3 | Search `fox 96` over 10k lines | ms |
| P4 | Replace all on `large_10k_lines.txt` (`fox` → `cat`) | ms; undo it |
| P5 | `large_one_line_200k.txt`: search `ba` (≈99,999 overlapping matches) | Completes, no quadratic blow-up |
| P6 | Undo ×10,000 after many edits | ms; stack ops O(1) |
