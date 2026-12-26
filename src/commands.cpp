#include <iostream>
#include "commands.h"

// ------------------------------------------------------------
// Insert text (the text may contain '\n')
// ------------------------------------------------------------
bool cmdInsert(Document& doc, UndoManager& undo, bool& modified, Position at, const char* text)
{
    // Worksheet rule: validate first, change the document second, and record
    // only after the change succeeds. This prevents failed commands from
    // creating fake history entries.
    // 1. check
    if (textLength(text) == 0) { std::cout << "Error: nothing to insert.\n"; return false; }
    if (!isValidPos(doc, at))  { std::cout << "Error: invalid position.\n";  return false; }

    // 2. apply with the Document's own insertRaw (returns -1 on failure)
    if (doc.insertRaw(at.line, at.column, text) < 0) { std::cout << "Error: insert failed.\n"; return false; }

    // 3. build the Record (it copies the text), 4. push it (only because the change worked)
    Record r;
    r.add(ChangeType::Insert, at, text);
    undo.record(r);

    modified = true;
    return true;
}

// Worksheet rule: a new line is just an Insert whose text is one line break.
// Reusing cmdInsert means newline changes get the same undo behavior.
bool cmdNewLine(Document& doc, UndoManager& undo, bool& modified, Position at)
{
    return cmdInsert(doc, undo, modified, at, "\n");
}

// ------------------------------------------------------------
// Delete the range [from, to)  (it may cross lines)
// ------------------------------------------------------------
bool cmdDelete(Document& doc, UndoManager& undo, bool& modified, Position from, Position to)
{
    // A Delete record must save the exact removed text, including spaces and
    // line breaks. That saved text is what Undo will insert again.
    if (!isValidPos(doc, from) || !isValidPos(doc, to))
    {
        std::cout << "Error: invalid position.\n";
        return false;
    }
    if (!posBefore(from, to))
    {
        std::cout << "Error: empty range or start is after end.\n";
        return false;
    }

    char* removed = doc.deleteRaw(from, to);       // deleteRaw hands the old text back: we own it now
    if (removed == nullptr)
    {
        std::cout << "Error: delete failed.\n";
        return false;
    }

    Record r;
    r.add(ChangeType::Delete, from, removed);      // the Record makes its own copy...
    delete[] removed;                              // ...so we free ours
    undo.record(r);

    modified = true;
    return true;
}

// ------------------------------------------------------------
// Delete whole lines firstLine..lastLine (1-based, inclusive).
// Turned into ONE range that includes a line break, then handed to cmdDelete.
// ------------------------------------------------------------
bool cmdDeleteLines(Document& doc, UndoManager& undo, bool& modified, int firstLine, int lastLine)
{
    // Whole-line deletion is converted into one text range so it still
    // produces one user-command record and can be undone in one press.
    int n = doc.lineCount();
    if (firstLine < 1 || lastLine > n || firstLine > lastLine)
    {
        std::cout << "Error: invalid line range.\n";
        return false;
    }

    Position from, to;
    if (lastLine < n)
    {
        // Not the last line: from the start of firstLine up to the start of the line after lastLine.
        from = makePos(firstLine, 0);
        to   = makePos(lastLine + 1, 0);
    }
    else if (firstLine > 1)
    {
        // Includes the last line: start at the END of the previous line so its line break goes too.
        from = makePos(firstLine - 1, doc.lineLength(firstLine - 1));
        to   = makePos(lastLine, doc.lineLength(lastLine));
    }
    else
    {
        // Every line: the Document keeps one empty line.
        from = makePos(1, 0);
        to   = makePos(n, doc.lineLength(n));
    }
    return cmdDelete(doc, undo, modified, from, to);
}

// ------------------------------------------------------------
// Replace helpers
// ------------------------------------------------------------

// Replace oldText at 'at' with newText and add what happened to 'r'.
// Returns false if a Document call failed; 'r' then holds exactly what was applied so far.
static bool replaceAt(Document& doc, Position at, const char* oldText,
                      const char* newText, Record& r)
{
    // Replacement is composed from the two basic actions:
    // delete the old text, then insert the new text at the same position.
    char* removed = doc.deleteRaw(at, endPos(at, oldText));
    if (removed == nullptr)
        return false;
    r.add(ChangeType::Delete, at, removed);
    delete[] removed;

    if (textLength(newText) > 0)
    {
        if (doc.insertRaw(at.line, at.column, newText) < 0)
            return false;
        r.add(ChangeType::Insert, at, newText);
    }
    return true;
}

// Positions of every non-overlapping match, left to right, in the CURRENT text.
// Shared by cmdSearch and cmdReplaceAll.
static Vector<Position> findAll(const Document& doc, const char* pattern)
{
    Vector<Position> matches;
    int m = textLength(pattern);

    for (int line = 1; line <= doc.lineCount(); line++)
    {
        char* text = doc.getText(makePos(line, 0), makePos(line, doc.lineLength(line)));
        if (text == nullptr)
            continue;

        int found = findText(text, pattern, 0);
        while (found != -1)
        {
            matches.pushback(makePos(line, found));
            found = findText(text, pattern, found + m);     // skip past it: no overlap
        }
        delete[] text;
    }
    return matches;
}

bool cmdReplaceOne(Document& doc, UndoManager& undo, bool& modified, Position at,
                   const char* oldText, const char* newText)
{
    if (textLength(oldText) == 0)      { std::cout << "Error: nothing to replace.\n"; return false; }
    if (sameText(oldText, newText))    { std::cout << "No change: same text.\n";      return false; }

    char* actual = doc.getText(at, endPos(at, oldText));   // nullptr if out of range
    bool found = (actual != nullptr && sameText(actual, oldText));
    delete[] actual;                                // delete[] nullptr is safe
    if (!found)
    {
        std::cout << "Error: the old text is not at that position.\n";
        return false;
    }

    Record r;
    if (!replaceAt(doc, at, oldText, newText, r))
    {
        reverseRecord(doc, r);                      // roll back whatever was applied
        std::cout << "Error: replace failed.\n";
        return false;
    }

    undo.record(r);                                 // one Record with one or two Changes
    modified = true;
    return true;
}

int cmdReplaceAll(Document& doc, UndoManager& undo, bool& modified,
                  const char* oldText, const char* newText)
{
    if (textLength(oldText) == 0 || findText(oldText, "\n", 0) != -1)
    {
        std::cout << "Error: search text must be one non-empty line.\n";
        return -1;
    }
    if (sameText(oldText, newText))
    {
        std::cout << "0 replacements\n";
        return 0;
    }

    // Find positions before changing the document. The Record below groups
    // every replacement, so one user command still means one Undo.
    Vector<Position> matches = findAll(doc, oldText);   // found in the ORIGINAL text
    if (matches.size() == 0)
    {
        std::cout << "0 replacements\n";                // push nothing, not even an empty Record
        return 0;
    }

    Record r;
    // Apply from the LAST match to the first. A replacement moves only text
    // to its right, so earlier saved positions remain correct.
    for (int i = matches.size() - 1; i >= 0; i--)
    {
        if (!replaceAt(doc, matches[i], oldText, newText, r))
        {
            reverseRecord(doc, r);
            std::cout << "Error: replace all failed. Nothing was changed.\n";
            return -1;
        }
    }

    undo.record(r);                                     // ONE Record for the whole command
    modified = true;
    std::cout << matches.size() << " replacements\n";
    return matches.size();
}

// ------------------------------------------------------------
// Search (read-only)
// Reports whether the text occurs and where every match starts.
// It never changes the Document, never creates a Record and never touches
// the modified flag, so it takes a const Document and no UndoManager.
// Returns the number of matches, or -1 on error.
// ------------------------------------------------------------
int cmdSearch(const Document& doc, const char* pattern)
{
    // Same rule as Replace All: the search text is one non-empty line.
    if (textLength(pattern) == 0 || findText(pattern, "\n", 0) != -1)
    {
        std::cout << "Error: search text must be one non-empty line.\n";
        return -1;
    }
    if (doc.getLength() == 0)
    {
        std::cout << "The document is empty. Nothing to search.\n";
        return 0;
    }

    Vector<Position> matches = findAll(doc, pattern);   // left to right, non-overlapping
    if (matches.size() == 0)
    {
        std::cout << "\"" << pattern << "\" was not found.\n";
        return 0;
    }

    std::cout << "\"" << pattern << "\" found " << matches.size() << " time(s):\n";
    for (int i = 0; i < matches.size(); i++)
        std::cout << "  " << (i + 1) << ". line " << matches[i].line
                  << ", start column " << matches[i].column << ", end column " << matches[i].column+textLength(pattern)<< "\n";
    return matches.size();
}

// ------------------------------------------------------------
// Undo, and New / Open
// ------------------------------------------------------------
bool cmdUndo(Document& doc, UndoManager& undo, bool& modified)
{
    // Undo reverses exactly one newest user command. It never records the
    // reverse operation as a new command, otherwise Undo would undo itself.
    if (!undo.undo(doc))
        return false;
    modified = true;       // after an Undo the document may differ from the file: never restore the old flag
    return true;
}

void cmdAfterNewOrOpen(UndoManager& undo, bool& modified)
{
    undo.clear();          // old Records describe a document that no longer exists
    modified = false;
}
