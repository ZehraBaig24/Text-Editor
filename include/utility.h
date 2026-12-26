// utility.h - small helpers for the Undo module.
// Everything here is something Document does NOT already give us.
// (Inserting / deleting / reading text is done by calling Document directly.)
// Conventions (the Document's own): line is 1-based, column is 0-based.
// OWNERSHIP RULE: a function that returns a char* hands you a new[] array. YOU must delete[] it.
#ifndef UTILITY_H
#define UTILITY_H

#include "Document.hpp"

// ---------- plain C-string helpers (no <string>, no <cstring>) ----------
int   textLength(const char* s);                                   // 0 for nullptr
char* copyChars(const char* s);                                    // new[] copy; caller owns it
bool  sameText(const char* a, const char* b);
int   findText(const char* text, const char* pattern, int from);   // first start index >= from, or -1

// ---------- Position helpers ----------
Position makePos(int line, int column);
bool     posBefore(Position a, Position b);                        // true if a is strictly before b
bool     isValidPos(const Document& d, Position p);                // built only from Document's public functions
Position endPos(Position start, const char* text);                // where 'text' ends if it starts at 'start'

#endif // UTILITY_H
