# editor_tests
- `fixtures/`  – 16 input files (empty, no trailing newline, CRLF, unicode, special chars, overlap cases, large 10k-line and 200k-char files, ...)
- `expected/`  – expected saved documents after specific edits, plus `expected_search_and_stats.json`
- `TEST_CASES.md` – ~70 test cases keyed to the CEP's features (file ops, display, insert, delete, search, replace, undo, error handling) plus performance runs
- `check.sh` – byte-exact compare of an editor-saved file against an expected file
- `generate.py` – regenerates all fixtures/expected files
1. Compile
Open PowerShell in the project folder:
cd "C:\Users\me\Downloads\FINAL TEXT EDITOR"

g++ -std=c++11 -Wall -Wextra -o texteditor.exe main.cpp Document.cpp DocumentManager.cpp utility.cpp undo_manager.cpp commands.cpp
Then run:
.\texteditor.exe
2. Run a basic insert test
Choose 3 — Load from file
3. Enter:
editor_tests\fixtures\single_line.txt
4. Choose 2 — Insert text
5. Enter position
1 7
6. Enter text
big 
7. Choose 11 — Save as
Enter
editor_tests\saved_insert.txt
8. The displayed text should be:
Hello, big world!