// stack.h - a Stack with a size limit (10).
// It has a size limit. When it is full, push drops the OLDEST item by shifting
// every item one place toward the bottom, then the new item goes on top.
// Stored in a Vector. tos_ is the index of the top item (-1 when the stack is empty).
#ifndef STACK_H
#define STACK_H

#include "Vectors.hpp"

template <typename T>
class Stack
{
    Vector<T> items_;
    const int limit_;
    int tos_;                            // top of stack: index of the newest item, -1 = empty

public:
    Stack() : items_(), limit_(10), tos_(-1) {}

    // No copies: a stack of records can be big, and copying it by accident is a bug.
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& value)
    {
        if (tos_ == limit_ - 1)          // full: drop the oldest
        {
            items_.erase(0);             // Vector shifts every item down one place
            tos_--;                      // one item left, so the top moves down one
        }
        items_.pushback(value);          // the new item goes on top
        tos_++;                          // the top moves up one
    }

    bool pop(T& out)                     // false when empty: never crash
    {
        if (tos_ == -1)
            return false;

        out = items_[tos_];              // newest item goes to the caller
        items_[tos_] = T();              // free what the slot owned NOW (popback only does size--)
        items_.popback();
        tos_--;                          // the top moves down one
        return true;
    }

    bool isEmpty() const { return tos_ == -1; }
    int size() const { return tos_ + 1; }
    int limit() const { return limit_; }

    const T& top() const                 // only call when the stack is not empty
    {
        return items_[tos_];
    }

    void clear()                         // destroys every stored item (clear() alone would leak them)
    {
        for (int i = 0; i <= tos_; i++)
            items_[i] = T();
        items_.clear();
        tos_ = -1;
    }
};

#endif // STACK_H
