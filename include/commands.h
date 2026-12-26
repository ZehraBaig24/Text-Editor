// The command layer. Every handler follows the same 6 steps:
//   check -> apply with a raw function -> build the Record -> undo.record() -> modified = true -> report.
// (cmdSearch is the one exception: it only reads the document, so it has no Record and no modified flag.)
// Text arguments are plain null-terminated char arrays (const char*); the handlers never keep your pointer.
// Positions use the Document's convention: line 1-based, column 0-based.
#ifndef COMMANDS_H
#define COMMANDS_H

#include "utility.h"
#include "undo_manager.h"

bool cmdInsert(Document& doc, UndoManager& undo, bool& modified, Position at, const char* text);
bool cmdNewLine(Document& doc, UndoManager& undo, bool& modified, Position at);
bool cmdDelete(Document& doc, UndoManager& undo, bool& modified, Position from, Position to);
bool cmdDeleteLines(Document& doc, UndoManager& undo, bool& modified, int firstLine, int lastLine);
bool cmdReplaceOne(Document& doc, UndoManager& undo, bool& modified, Position at,
                   const char* oldText, const char* newText);
int  cmdReplaceAll(Document& doc, UndoManager& undo, bool& modified,
                   const char* oldText, const char* newText);   // returns the number of replacements (-1 on error)
int  cmdSearch(const Document& doc, const char* pattern);       // prints every match; returns the number of matches (-1 on error)
bool cmdUndo(Document& doc, UndoManager& undo, bool& modified);
void cmdAfterNewOrOpen(UndoManager& undo, bool& modified);      // call after New / Open replaced the document

#endif // COMMANDS_H
