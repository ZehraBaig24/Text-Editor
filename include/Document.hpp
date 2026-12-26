
#ifndef DOCUMENT_HPP
#define DOCUMENT_HPP

#include "Vectors.hpp"

#ifndef POSITION_HPP
#define POSITION_HPP

struct Position
{
    int line;
    int column;
};

#endif

class Document
{
private:
    // Each element points to a dynamically allocated line.
    Vector<char*> lines;

    // Internal helper functions.
    char* copyText(const char* text) const;
    bool isValidPosition(Position position) const;
    bool isValidLine(int line) const;

public:
    // Constructor and destructor.
    Document();
    ~Document();

    // Prevent shallow copying of dynamically allocated lines.
    Document(const Document&) = delete;
    Document& operator=(const Document&) = delete;

    // Character operations.
    int insertCharacter(Position position, char character);
    char deleteCharacter(Position position);
    char getCharacterAt(Position position) const;

    // Text operations.
    int insertText(Position position, const char* text);
    char* deleteText(Position start, Position end);
    char* getText(Position start, Position end) const;

    // Line operations.
    bool insertLine(int line, const char* text);
    bool deleteLine(int line);

    // Document information.
    int lineCount() const;
    int lineLength(int line) const;
    int getLength() const;

    // Display operation.
    void displayText() const;

    // Shared functions for group integration.
    int insertRaw(int line, int column, const char* text);
    char* deleteRaw(Position start, Position end);
};

#endif
