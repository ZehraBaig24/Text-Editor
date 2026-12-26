// Change = one basic action (insert or delete). Record = everything ONE user command did.
#ifndef RECORD_H
#define RECORD_H

#include <iostream>
#include "utility.h"
#include "Vectors.hpp"

enum class ChangeType { Insert, Delete };

// A Change OWNS its text (a dynamic char array), so it needs the rule of three:
// destructor + copy constructor + copy assignment. Without them, copies would share one
// array and both would delete[] it: a double free.
struct Change
{
    ChangeType type;
    Position pos;        // where it started (Document convention: line 1-based, column 0-based)
    char* text;          // the text inserted (Insert) or removed (Delete); may contain '\n'. Never nullptr.

    Change() : type(ChangeType::Insert), pos(makePos(1, 0)), text(copyChars("")) {}   // Vector needs a default Change
    Change(ChangeType t, Position p, const char* s) : type(t), pos(p), text(copyChars(s)) {}
    Change(const Change& other) : type(other.type), pos(other.pos), text(copyChars(other.text)) {}

    Change& operator=(const Change& other)
    {
        if (this == &other)
            return *this;
        char* fresh = copyChars(other.text);   // build the copy first...
        delete[] text;                         // ...then release the old array
        text = fresh;
        type = other.type;
        pos = other.pos;
        return *this;
    }

    ~Change() { delete[] text; }
};

struct Record
{
    // One Record equals one user command. A command such as Replace All can
    // contain many basic changes but is still undone with one stack pop.
    Vector<Change> changes;   // in the order they were applied

    void add(ChangeType type, Position pos, const char* text)   // copies the text
    {
        changes.pushback(Change(type, pos, text));
    }
};

//ONLY FOR DEBUGGING NOT FOR TEXT EDITOR
inline void printEscaped(const char* text)         // print with line breaks made visible
{
    for (int i = 0; i < textLength(text); i++)
    {
        if (text[i] == '\n') std::cout << "\\n";
        else std::cout << text[i];
    }
}

inline void printRecord(const Record& r)
{
    for (int i = 0; i < r.changes.size(); i++)
    {
        const Change& c = r.changes[i];
        std::cout << (c.type == ChangeType::Insert ? "INS" : "DEL")
                  << " (" << c.pos.line << "," << c.pos.column << ") \"";
        printEscaped(c.text);
        std::cout << "\" ";
    }
    std::cout << "\n";
}

#endif // RECORD_H
