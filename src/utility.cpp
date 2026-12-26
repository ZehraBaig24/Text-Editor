#include "utility.h"

int textLength(const char* s)
{
    int n = 0;
    if (s != nullptr)
        while (s[n] != '\0')
            n++;
    return n;
}

char* copyChars(const char* s)
{
    int length = textLength(s);
    char* copy = new char[length + 1];
    for (int i = 0; i < length; i++)
        copy[i] = s[i];
    copy[length] = '\0';
    return copy;
}

bool sameText(const char* a, const char* b)
{
    int length = textLength(a);
    if (length != textLength(b))
        return false;
    for (int i = 0; i < length; i++)
        if (a[i] != b[i])
            return false;
    return true;
}

int findText(const char* text, const char* pattern, int from)
{
    int n = textLength(text);
    int m = textLength(pattern);
    if (m == 0 || from < 0)
        return -1;

    for (int i = from; i + m <= n; i++)
    {
        int j = 0;
        while (j < m && text[i + j] == pattern[j])
            j++;
        if (j == m)
            return i;
    }
    return -1;
}

Position makePos(int line, int column)
{
    Position p;
    p.line = line;
    p.column = column;
    return p;
}

bool posBefore(Position a, Position b)
{
    return a.line < b.line || (a.line == b.line && a.column < b.column);
}

bool isValidPos(const Document& d, Position p)
{
    if (p.line < 1 || p.line > d.lineCount())
        return false;
    return p.column >= 0 && p.column <= d.lineLength(p.line);   // column == length means "end of line"
}

Position endPos(Position start, const char* text)
{
    int length = textLength(text);
    int breaks = 0;
    int lastBreak = -1;

    for (int i = 0; i < length; i++)
        if (text[i] == '\n')
        {
            breaks++;
            lastBreak = i;
        }

    if (breaks == 0)                                   // same line: column moves right
        return makePos(start.line, start.column + length);

    // each '\n' moves down one line; the column is the length of the piece after the last '\n'
    return makePos(start.line + breaks, length - lastBreak - 1);
}
