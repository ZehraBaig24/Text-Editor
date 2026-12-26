#include "undo_manager.h"

void UndoManager::record(const Record& r)
{
    if (r.changes.size() == 0)         // never store an empty Record
        return;
    history_.push(r);
}

// Reverse ONE basic change by calling the Document's own shared functions.
static bool reverseChange(Document& d, const Change& c)
{
    if (c.type == ChangeType::Insert)
    {
        // The reverse of Insert is Delete of exactly the text that was inserted.
        char* removed = d.deleteRaw(c.pos, endPos(c.pos, c.text));
        if (removed == nullptr)
            return false;

        // Safety check: the document must hold exactly what the record says.
        bool same = sameText(removed, c.text);
        delete[] removed;
        return same;
    }

    // The reverse of Delete is Insert of the saved text (spaces and line breaks included).
    return d.insertRaw(c.pos.line, c.pos.column, c.text) >= 0;
}

// Reverses every Change of a Record, LAST change first.
bool reverseRecord(Document& d, const Record& r)
{
    for (int i = r.changes.size() - 1; i >= 0; i--)
        if (!reverseChange(d, r.changes[i]))
            return false;
    return true;
}

bool UndoManager::undo(Document& d)
{
    Record r;
    if (!history_.pop(r))              // LIFO: the newest record comes out first
    {
        std::cout << "Nothing to undo\n";
        return false;
    }

    if (!reverseRecord(d, r))
    {
        std::cout << "Internal error: Undo failed. The history was cleared.\n";
        history_.clear();              // history no longer matches the document
        return false;
    }
    return true;
}

//FOR DEBUGGING PURPOSE
void UndoManager::printHistory()
{
    std::cout << "History (" << history_.size() << " records, newest first)\n";

    Stack<Record> temp;   // big enough for everything: it never drops anything
    Record r;
    int number = 0;

    while (history_.pop(r))                // newest comes off first, so print in this order
    {
        std::cout << "  #" << number++ << ": ";
        printRecord(r);
        temp.push(r);
    }
    while (temp.pop(r))                    // pour back: the original order is restored
        history_.push(r);
}
