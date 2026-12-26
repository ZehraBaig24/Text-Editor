// main.cpp - console interface of the text editor.
// It connects the DocumentManager (create / open / load / save ...) with the
// editing commands (insert / delete / replace / search / undo) in commands.h.
//
// Conventions: line numbers start at 1, column numbers start at 0.
// In typed text, write \n for a line break and \\ for a backslash.

#include <stdio.h>
#include "DocumentManager.h"
#include "commands.h"

static const int INPUT_SIZE = 1024;
static bool inputClosed = false;      // becomes true when the keyboard input ends (Ctrl+D / Ctrl+Z)

// ------------------------------------------------------------
// Input helpers
// ------------------------------------------------------------

// Reads one line from the keyboard into buffer (without the line break).
static bool readInput(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, size, stdin) == NULL)
    {
        inputClosed = true;
        buffer[0] = '\0';
        return false;
    }

    int length = textLength(buffer);

    // If the line was longer than the buffer, throw the rest away.
    if (length > 0 && buffer[length - 1] != '\n' && length == size - 1)
    {
        int c;
        while ((c = fgetc(stdin)) != EOF && c != '\n')
            ;
    }

    while (length > 0 && (buffer[length - 1] == '\n' || buffer[length - 1] == '\r'))
        buffer[--length] = '\0';

    return true;
}

static bool readInt(const char *prompt, int &value)
{
    char buffer[INPUT_SIZE];

    if (!readInput(prompt, buffer, INPUT_SIZE))
        return false;

    if (sscanf(buffer, "%d", &value) != 1)
    {
        printf("Error: please enter a number.\n");
        return false;
    }
    return true;
}

// Reads a position written as "line column", for example: 2 5
static bool readPosition(const char *prompt, Position &p)
{
    char buffer[INPUT_SIZE];
    int line, column;

    if (!readInput(prompt, buffer, INPUT_SIZE))
        return false;

    if (sscanf(buffer, "%d %d", &line, &column) != 2)
    {
        printf("Error: please enter two numbers, for example: 2 5\n");
        return false;
    }

    p = makePos(line, column);
    return true;
}

// Turns the two characters \n into a real line break and \\ into one backslash.
// The caller owns the returned array (delete[]).
static char *unescapeText(const char *input)
{
    int length = textLength(input);
    char *result = new char[length + 1];
    int index = 0;

    for (int i = 0; i < length; i++)
    {
        if (input[i] == '\\' && i + 1 < length && input[i + 1] == 'n')
        {
            result[index++] = '\n';
            i++;
        }
        else if (input[i] == '\\' && i + 1 < length && input[i + 1] == '\\')
        {
            result[index++] = '\\';
            i++;
        }
        else
        {
            result[index++] = input[i];
        }
    }

    result[index] = '\0';
    return result;
}

// ------------------------------------------------------------
// Display helpers
// ------------------------------------------------------------

static void showDocument(const Document &doc)
{
    printf("\n---------------- document ----------------\n");

    for (int line = 1; line <= doc.lineCount(); line++)
    {
        char *text = doc.getText(makePos(line, 0), makePos(line, doc.lineLength(line)));
        printf("%3d | %s\n", line, text != NULL ? text : "");
        delete[] text;
    }

    printf("------------------------------------------\n");
}

static void printMenu(DocumentManager &manager)
{
    printf("\n================ TEXT EDITOR ================\n");

    const char *name = manager.CurrentName();
    if (name == NULL)
    {
        printf("Current document: (none)\n");
    }
    else
    {
        printf("Current document: %s", name);
        if (*manager.GetModifiedFlag())
            printf("  [MODIFIED]");
        printf("\n");
    }

    printf("---------------------------------------------\n");

    // Two separate menus, each numbered from 1:
    //  - no document open  -> only the document functions
    //  - a document is open -> only the editing functions
    if (name == NULL)
    {
        printf("  1. Create new document\n");
        printf("  2. Open document (by name)\n");
        printf("  3. Load from file\n");
        printf("  4. Display documents list\n");
        printf("  5. Delete document\n");
    }
    else
    {
        printf("  1. Display text        8. Search text\n");
        printf("  2. Insert text         9. Undo\n");
        printf("  3. Insert new line    10. Save\n");
        printf("  4. Delete text range  11. Save as\n");
        printf("  5. Delete lines       12. Rename\n");
        printf("  6. Replace one        13. Close document\n");
        printf("  7. Replace all\n");
    }

    printf("  0. Exit\n");
    printf("=============================================\n");
}

// Returns false (and prints a message) when no document is open.
static bool requireDocument(DocumentManager &manager)
{
    if (manager.GetCurrentDocument() == NULL)
    {
        printf("No document is open. Create, open or load a document first.\n");
        return false;
    }
    return true;
}

// ------------------------------------------------------------
// Menu actions
// ------------------------------------------------------------

static void actionCreate(DocumentManager &manager)
{
    char name[INPUT_SIZE];
    if (!readInput("Enter new document name: ", name, INPUT_SIZE))
        return;

    if (manager.CreateDocument(name) != NULL)
        cmdAfterNewOrOpen(*manager.GetCurrentUndo(), *manager.GetModifiedFlag());
}

static void actionOpen(DocumentManager &manager)
{
    char name[INPUT_SIZE];
    if (!readInput("Enter document name to open: ", name, INPUT_SIZE))
        return;

    // Each document keeps its own undo history, so it is NOT cleared here.
    if (manager.OpenDocument(name) != NULL)
        showDocument(*manager.GetCurrentDocument());
}

static void actionLoad(DocumentManager &manager)
{
    char filename[INPUT_SIZE];
    if (!readInput("Enter file name to load (for example notes.txt): ", filename, INPUT_SIZE))
        return;

    if (manager.Load(filename) != NULL)
    {
        cmdAfterNewOrOpen(*manager.GetCurrentUndo(), *manager.GetModifiedFlag());
        showDocument(*manager.GetCurrentDocument());
    }
}

static void actionSaveAs(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    char filename[INPUT_SIZE];
    if (!readInput("Enter new file name (including .txt): ", filename, INPUT_SIZE))
        return;

    manager.SaveAs(filename);
}

static void actionRename(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    char name[INPUT_SIZE];
    if (!readInput("Enter new document name: ", name, INPUT_SIZE))
        return;

    manager.RenameDocument(name);
}

static void actionDelete(DocumentManager &manager)
{
    char name[INPUT_SIZE];
    if (!readInput("Enter name of the document to delete: ", name, INPUT_SIZE))
        return;

    char answer[INPUT_SIZE];
    if (!readInput("This also deletes its file from the disk. Continue? (Y/N): ", answer, INPUT_SIZE))
        return;

    if (answer[0] != 'Y' && answer[0] != 'y')
    {
        printf("Delete cancelled.\n");
        return;
    }

    manager.DeleteDocument(name);
}

static void actionInsertText(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    Position at;
    char input[INPUT_SIZE];

    if (!readPosition("Insert at position (line column): ", at))
        return;
    if (!readInput("Text to insert (use \\n for a line break): ", input, INPUT_SIZE))
        return;

    char *text = unescapeText(input);
    bool ok = cmdInsert(*manager.GetCurrentDocument(), *manager.GetCurrentUndo(),
                        *manager.GetModifiedFlag(), at, text);
    delete[] text;

    if (ok)
        showDocument(*manager.GetCurrentDocument());
}

static void actionNewLine(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    Position at;
    if (!readPosition("Break the line at position (line column): ", at))
        return;

    if (cmdNewLine(*manager.GetCurrentDocument(), *manager.GetCurrentUndo(),
                   *manager.GetModifiedFlag(), at))
        showDocument(*manager.GetCurrentDocument());
}

static void actionDeleteRange(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    Position from, to;
    if (!readPosition("Delete FROM position (line column): ", from))
        return;
    if (!readPosition("Delete UP TO position (line column, not included): ", to))
        return;

    if (cmdDelete(*manager.GetCurrentDocument(), *manager.GetCurrentUndo(),
                  *manager.GetModifiedFlag(), from, to))
        showDocument(*manager.GetCurrentDocument());
}

static void actionDeleteLines(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    char buffer[INPUT_SIZE];
    if (!readInput("Delete lines (first last, or one number for a single line): ", buffer, INPUT_SIZE))
        return;

    int first, last;
    int count = sscanf(buffer, "%d %d", &first, &last);

    if (count == 1)
        last = first;
    else if (count != 2)
    {
        printf("Error: please enter one or two line numbers.\n");
        return;
    }

    if (cmdDeleteLines(*manager.GetCurrentDocument(), *manager.GetCurrentUndo(),
                       *manager.GetModifiedFlag(), first, last))
        showDocument(*manager.GetCurrentDocument());
}

static void actionReplaceOne(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    Position at;
    char oldInput[INPUT_SIZE];
    char newInput[INPUT_SIZE];

    if (!readPosition("Position where the old text starts (line column): ", at))
        return;
    if (!readInput("Old text: ", oldInput, INPUT_SIZE))
        return;
    if (!readInput("New text (empty = just remove): ", newInput, INPUT_SIZE))
        return;

    char *oldText = unescapeText(oldInput);
    char *newText = unescapeText(newInput);

    bool ok = cmdReplaceOne(*manager.GetCurrentDocument(), *manager.GetCurrentUndo(),
                            *manager.GetModifiedFlag(), at, oldText, newText);
    delete[] oldText;
    delete[] newText;

    if (ok)
        showDocument(*manager.GetCurrentDocument());
}

static void actionReplaceAll(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    char oldInput[INPUT_SIZE];
    char newInput[INPUT_SIZE];

    if (!readInput("Text to find (one line): ", oldInput, INPUT_SIZE))
        return;
    if (!readInput("Replace with (empty = just remove): ", newInput, INPUT_SIZE))
        return;

    char *oldText = unescapeText(oldInput);
    char *newText = unescapeText(newInput);

    int count = cmdReplaceAll(*manager.GetCurrentDocument(), *manager.GetCurrentUndo(),
                              *manager.GetModifiedFlag(), oldText, newText);
    delete[] oldText;
    delete[] newText;

    if (count > 0)
        showDocument(*manager.GetCurrentDocument());
}

static void actionSearch(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    char input[INPUT_SIZE];
    if (!readInput("Text to search for (one line): ", input, INPUT_SIZE))
        return;

    char *text = unescapeText(input);
    cmdSearch(*manager.GetCurrentDocument(), text);     // read-only: no undo, no modified flag
    delete[] text;
}

static void actionUndo(DocumentManager &manager)
{
    if (!requireDocument(manager))
        return;

    if (cmdUndo(*manager.GetCurrentDocument(), *manager.GetCurrentUndo(),
                *manager.GetModifiedFlag()))
    {
        printf("Undo done.\n");
        showDocument(*manager.GetCurrentDocument());
    }
}

// ------------------------------------------------------------
// Main loop
// ------------------------------------------------------------

int main()
{
    DocumentManager manager;
    bool running = true;

    printf("Welcome to the Console Text Editor.\n");
    printf("Line numbers start at 1. Column numbers start at 0.\n");

    while (running && !inputClosed)
    {
        printMenu(manager);

        int choice;
        if (!readInt("Enter your choice: ", choice))
            continue;

        if (choice == 0)                      // Exit works in both menus
        {
            if (manager.Exit())
                running = false;
            continue;
        }

        if (manager.GetCurrentDocument() == NULL)
        {
            // ---------- menu 1: no document is open ----------
            switch (choice)
            {
            case 1: actionCreate(manager);      break;
            case 2: actionOpen(manager);        break;
            case 3: actionLoad(manager);        break;
            case 4: manager.DisplayDocuments(); break;
            case 5: actionDelete(manager);      break;
            default:
                printf("Invalid choice. Please enter a number from the menu.\n");
            }
        }
        else
        {
            // ---------- menu 2: a document is open ----------
            switch (choice)
            {
            case 1:  showDocument(*manager.GetCurrentDocument()); break;
            case 2:  actionInsertText(manager);  break;
            case 3:  actionNewLine(manager);     break;
            case 4:  actionDeleteRange(manager); break;
            case 5:  actionDeleteLines(manager); break;
            case 6:  actionReplaceOne(manager);  break;
            case 7:  actionReplaceAll(manager);  break;
            case 8:  actionSearch(manager);      break;
            case 9:  actionUndo(manager);        break;
            case 10: manager.Save();             break;
            case 11: actionSaveAs(manager);      break;
            case 12: actionRename(manager);      break;
            case 13: manager.CloseDocument();    break;
            default:
                printf("Invalid choice. Please enter a number from the menu.\n");
            }
        }
    }

    if (inputClosed)
        printf("\nInput closed. Exiting.\n");

    printf("Goodbye.\n");
    return 0;
}