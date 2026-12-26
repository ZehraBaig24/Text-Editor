
#include "Document.hpp"
#include <iostream>
#include <new>

// ==========================================
// CONSTRUCTOR AND DESTRUCTOR
// ==========================================

Document::Document()
{
    // A document initially contains one empty line.
    char* emptyLine = new char[1];
    emptyLine[0] = '\0';

    lines.pushback(emptyLine);
}

Document::~Document()
{
    // Release memory allocated for every line.
    for (int i = 0; i < lines.size(); i++)
    {
        delete[] lines[i];
    }
}

// ==========================================
// INTERNAL HELPER FUNCTIONS
// ==========================================

char* Document::copyText(const char* text) const
{
    if (text == nullptr)
        return nullptr;

    int length = 0;

    while (text[length] != '\0')
        length++;

    char* copy = new char[length + 1];

    for (int i = 0; i < length; i++)
        copy[i] = text[i];

    copy[length] = '\0';

    return copy;
}

bool Document::isValidLine(int line) const
{
    return (line >= 1 && line <= lines.size());
}

bool Document::isValidPosition(Position position) const
{
    if (!isValidLine(position.line))
        return false;

    if (position.column < 0 ||
        position.column > lineLength(position.line))
        return false;

    return true;
}

// ==========================================
// DOCUMENT INFORMATION
// ==========================================

int Document::lineCount() const
{
    return lines.size();
}

int Document::lineLength(int line) const
{
    if (!isValidLine(line))
        return -1;

    int length = 0;

    while (lines[line - 1][length] != '\0')
        length++;

    return length;
}

int Document::getLength() const
{
    int totalLength = 0;

    for (int i = 1; i <= lineCount(); i++)
        totalLength += lineLength(i);

    // Newline separators are not included.
    return totalLength;
}

// ==========================================
// CHARACTER OPERATIONS
// ==========================================

int Document::insertCharacter(Position position, char character)
{
    if (!isValidPosition(position))
        return -1;

    char text[2];

    text[0] = character;
    text[1] = '\0';

    return insertRaw(position.line, position.column, text);
}

char Document::deleteCharacter(Position position)
{
    if (!isValidPosition(position))
        return '\0';

    // Delete an ordinary character.
    if (position.column < lineLength(position.line))
    {
        char deleted = lines[position.line - 1][position.column];

        Position end = position;
        end.column++;

        char* removed = deleteRaw(position, end);

        if (removed == nullptr)
            return '\0';

        delete[] removed;

        return deleted;
    }

    // Delete the newline between two lines.
    if (position.line < lineCount())
    {
        Position end;
        end.line = position.line + 1;
        end.column = 0;

        char* removed = deleteRaw(position, end);

        if (removed == nullptr)
            return '\0';

        delete[] removed;

        return '\n';
    }

    return '\0';
}

char Document::getCharacterAt(Position position) const
{
    if (!isValidPosition(position))
        return '\0';

    if (position.column == lineLength(position.line))
        return '\0';

    return lines[position.line - 1][position.column];
}

// ==========================================
// TEXT OPERATIONS
// ==========================================

int Document::insertText(Position position, const char* text)
{
    if (!isValidPosition(position))
        return -1;

    return insertRaw(position.line, position.column, text);
}

char* Document::deleteText(Position start, Position end)
{
    return deleteRaw(start, end);
}

char* Document::getText(Position start, Position end) const
{
    if (!isValidPosition(start) ||
        !isValidPosition(end))
        return nullptr;

    // Check that start is not after end.
    if (start.line > end.line ||
        (start.line == end.line &&
         start.column > end.column))
        return nullptr;

    int totalLength = 0;

    // Calculate the required memory.
    for (int line = start.line; line <= end.line; line++)
    {
        int firstColumn = 0;
        int lastColumn = lineLength(line);

        if (line == start.line)
            firstColumn = start.column;

        if (line == end.line)
            lastColumn = end.column;

        totalLength += lastColumn - firstColumn;

        if (line < end.line)
            totalLength++;
    }

    char* result = new char[totalLength + 1];

    int index = 0;

    // Copy the requested text.
    for (int line = start.line; line <= end.line; line++)
    {
        int firstColumn = 0;
        int lastColumn = lineLength(line);

        if (line == start.line)
            firstColumn = start.column;

        if (line == end.line)
            lastColumn = end.column;

        for (int column = firstColumn;
             column < lastColumn; column++)
        {
            result[index++] = lines[line - 1][column];
        }

        if (line < end.line)
            result[index++] = '\n';
    }

    result[index] = '\0';

    return result;
}

// ==========================================
// LINE OPERATIONS
// ==========================================

bool Document::insertLine(int line, const char* text)
{
    if (text == nullptr)
        return false;

    // Valid positions: before an existing line
    // or immediately after the last line.
    if (line < 1 || line > lineCount() + 1)
        return false;

    // This operation accepts one line only.
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == '\n')
            return false;
    }

    char* newLine = copyText(text);

    if (newLine == nullptr)
        return false;

    try
    {
        // Reserve capacity before changing the document.
        lines.reserve(lines.size() + 1);
    }
    catch (...)
    {
        delete[] newLine;
        return false;
    }

    if (!lines.insert(line - 1, newLine))
    {
        delete[] newLine;
        return false;
    }

    return true;
}

bool Document::deleteLine(int line)
{
    if (!isValidLine(line))
        return false;

    int index = line - 1;

    // Preserve the document's one-line minimum.
    if (lineCount() == 1)
    {
        char* emptyLine = nullptr;

        try
        {
            emptyLine = new char[1];
        }
        catch (...)
        {
            return false;
        }

        emptyLine[0] = '\0';

        delete[] lines[0];
        lines[0] = emptyLine;

        return true;
    }

    delete[] lines[index];

    return lines.erase(index);
}

// ==========================================
// DISPLAY OPERATION
// ==========================================

void Document::displayText() const
{
    for (int i = 0; i < lineCount(); i++)
    {
        std::cout << lines[i];

        if (i < lineCount() - 1)
            std::cout << '\n';
    }
}

// ==========================================
// SHARED RAW INSERTION FUNCTION
// ==========================================

int Document::insertRaw(int line, int column, const char* text)
{
    if (text == nullptr || !isValidLine(line))
        return -1;

    int oldLength = lineLength(line);

    if (column < 0 || column > oldLength)
        return -1;

    int textLength = 0;
    int newlineCount = 0;

    while (text[textLength] != '\0')
    {
        if (text[textLength] == '\n')
            newlineCount++;

        textLength++;
    }

    if (textLength == 0)
        return column;

    int lineIndex = line - 1;

    // CASE 1: Insertion without newline.
    if (newlineCount == 0)
    {
        char* updatedLine = nullptr;

        try
        {
            updatedLine = new char[oldLength + textLength + 1];
        }
        catch (...)
        {
            return -1;
        }

        int index = 0;

        for (int i = 0; i < column; i++)
            updatedLine[index++] = lines[lineIndex][i];

        for (int i = 0; i < textLength; i++)
            updatedLine[index++] = text[i];

        for (int i = column; i < oldLength; i++)
            updatedLine[index++] = lines[lineIndex][i];

        updatedLine[index] = '\0';

        delete[] lines[lineIndex];
        lines[lineIndex] = updatedLine;

        return column + textLength;
    }

    // CASE 2: Insertion containing newline characters.
    int newLineCount = newlineCount + 1;

    char** newLines = nullptr;

    try
    {
        newLines = new char*[newLineCount];

        for (int i = 0; i < newLineCount; i++)
            newLines[i] = nullptr;

        int segmentStart = 0;
        int segmentNumber = 0;

        for (int i = 0; i <= textLength; i++)
        {
            if (text[i] == '\n' || text[i] == '\0')
            {
                int segmentLength = i - segmentStart;

                int prefixLength =
                    (segmentNumber == 0) ? column : 0;

                int suffixLength =
                    (segmentNumber == newLineCount - 1)
                    ? oldLength - column : 0;

                int newLength =
                    prefixLength + segmentLength + suffixLength;

                char* newLine = new char[newLength + 1];

                int index = 0;

                // Preserve the original prefix.
                if (segmentNumber == 0)
                {
                    for (int j = 0; j < column; j++)
                        newLine[index++] = lines[lineIndex][j];
                }

                // Insert the current text segment.
                for (int j = segmentStart; j < i; j++)
                    newLine[index++] = text[j];

                // Preserve the original suffix.
                if (segmentNumber == newLineCount - 1)
                {
                    for (int j = column; j < oldLength; j++)
                        newLine[index++] = lines[lineIndex][j];
                }

                newLine[index] = '\0';

                newLines[segmentNumber] = newLine;

                segmentNumber++;
                segmentStart = i + 1;
            }
        }

        // Reserve before changing the original document.
        lines.reserve(lines.size() + newlineCount);
    }
    catch (...)
    {
        if (newLines != nullptr)
        {
            for (int i = 0; i < newLineCount; i++)
                delete[] newLines[i];

            delete[] newLines;
        }

        return -1;
    }

    // Replace the original line with the first new line.
    delete[] lines[lineIndex];
    lines[lineIndex] = newLines[0];

    // Insert the remaining lines.
    for (int i = 1; i < newLineCount; i++)
    {
        // Capacity was reserved above, so this insertion
        // does not need another allocation.
        lines.insert(lineIndex + i, newLines[i]);
    }

    delete[] newLines;

    // Return the cursor column on the final inserted line.
    int finalColumn = 0;

    for (int i = textLength - 1;
         i >= 0 && text[i] != '\n'; i--)
    {
        finalColumn++;
    }

    return finalColumn;
}

// ==========================================
// SHARED RAW DELETION FUNCTION
// ==========================================

char* Document::deleteRaw(Position start, Position end)
{
    if (!isValidPosition(start) ||
        !isValidPosition(end))
        return nullptr;

    if (start.line > end.line ||
        (start.line == end.line &&
         start.column > end.column))
        return nullptr;

    // Save the deleted content before modifying the document.
    char* deletedText = getText(start, end);

    if (deletedText == nullptr)
        return nullptr;

    // Empty range: nothing to modify.
    if (start.line == end.line &&
        start.column == end.column)
        return deletedText;

    int startIndex = start.line - 1;
    int endIndex = end.line - 1;

    int endLength = lineLength(end.line);

    int prefixLength = start.column;
    int suffixLength = endLength - end.column;

    char* mergedLine = nullptr;

    try
    {
        mergedLine = new char[prefixLength + suffixLength + 1];
    }
    catch (...)
    {
        delete[] deletedText;
        return nullptr;
    }

    int index = 0;

    // Preserve the text before the deletion.
    for (int i = 0; i < start.column; i++)
        mergedLine[index++] = lines[startIndex][i];

    // Preserve the text after the deletion.
    for (int i = end.column; i < endLength; i++)
        mergedLine[index++] = lines[endIndex][i];

    mergedLine[index] = '\0';

    if (startIndex == endIndex)
    {
        // Deletion within one line.
        delete[] lines[startIndex];
        lines[startIndex] = mergedLine;
    }
    else
    {
        // Deletion across multiple lines.
        delete[] lines[startIndex];

        for (int i = startIndex + 1; i <= endIndex; i++)
            delete[] lines[i];

        // The merged text replaces the starting line.
        lines[startIndex] = mergedLine;

        // Remove the remaining affected line pointers.
        lines.erase(startIndex + 1, endIndex + 1);
    }

    // Caller owns this returned memory.
    return deletedText;
}
