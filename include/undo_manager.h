#ifndef UNDO_MANAGER_H
#define UNDO_MANAGER_H

#include "record.h"
#include "stack.h"

class UndoManager
{
    Stack<Record> history_;

public:
    UndoManager() : history_() {}

    void record(const Record& r);      // call ONLY after a command worked
    bool undo(Document& d);            // reverse the newest Record; false if there is none
    bool canUndo() const { return !history_.isEmpty(); }
    int size() const { return history_.size(); }
    void clear() { history_.clear(); } // New and Open call this
    void printHistory();               // newest first, for debugging (pops and restores, so not const)
};

// Reverses every Change of a Record, LAST change first.
// It only changes the Document according to the saved Record. Never records anything.
// Also used by the commands to roll back a command that fails halfway.
bool reverseRecord(Document& d, const Record& r);

#endif // UNDO_MANAGER_H
