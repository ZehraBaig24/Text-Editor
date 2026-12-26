#include "DocumentManager.h"
#include "utility.h"

DocumentManager::DocumentManager()
{
    head = NULL;
    currentDocument = NULL;
}

DocumentManager::~DocumentManager()
{
    DocumentNode *temp = head;

    while (temp != NULL)
    {
        DocumentNode *nextNode = temp->next;
        deleteNodeContents(temp);
        delete temp;
        temp = nextNode;
    }

    head = NULL;
    currentDocument = NULL;
}

int DocumentManager::stringLength(const char *text) const
{
    if (text == NULL)
        return 0;

    int length = 0;
    while (text[length] != '\0')
        length++;

    return length;
}

bool DocumentManager::stringsEqual(const char *first, const char *second) const
{
    if (first == NULL || second == NULL)
        return false;

    int i = 0;
    while (first[i] != '\0' && second[i] != '\0')
    {
        if (first[i] != second[i])
            return false;
        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

char *DocumentManager::copyString(const char *text) const
{
    if (text == NULL)
        return NULL;

    int length = stringLength(text);
    char *copy = new char[length + 1];

    for (int i = 0; i <= length; i++)
        copy[i] = text[i];

    return copy;
}

DocumentManager::DocumentNode *DocumentManager::findByName(const char *name) const
{
    DocumentNode *temp = head;

    while (temp != NULL)
    {
        if (stringsEqual(temp->name, name))
            return temp;
        temp = temp->next;
    }

    return NULL;
}

DocumentManager::DocumentNode *DocumentManager::findByFileName(const char *filename) const
{
    DocumentNode *temp = head;

    while (temp != NULL)
    {
        if (temp->filename != NULL &&
            temp->filename[0] != '\0' &&
            stringsEqual(temp->filename, filename))
            return temp;

        temp = temp->next;
    }

    return NULL;
}

// Builds a node with a fresh empty Document and a fresh UndoManager.
// filename may be "" for a document that has not been saved yet.
DocumentManager::DocumentNode *DocumentManager::makeNode(const char *name, const char *filename) const
{
    DocumentNode *node = new DocumentNode;

    node->name = copyString(name);
    node->filename = copyString(filename);
    node->doc = new Document();
    node->undo = new UndoManager();
    node->modified = false;
    node->next = NULL;

    return node;
}

void DocumentManager::appendNode(DocumentNode *node)
{
    if (head == NULL)
    {
        head = node;
        return;
    }

    DocumentNode *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = node;
}

void DocumentManager::deleteNodeContents(DocumentNode *node)
{
    if (node == NULL)
        return;

    // The node owns its Document and UndoManager (Document frees its own lines).
    delete node->doc;
    delete node->undo;
    delete[] node->name;
    delete[] node->filename;

    node->doc = NULL;
    node->undo = NULL;
    node->name = NULL;
    node->filename = NULL;
}

bool DocumentManager::fileExists(const char *filename) const
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
        return false;

    fclose(file);
    return true;
}

// Writes the current document to a file, one line at a time, each ending with '\n'.
bool DocumentManager::writeCurrentDocument(FILE *file) const
{
    if (file == NULL || currentDocument == NULL || currentDocument->doc == NULL)
        return false;

    const Document *doc = currentDocument->doc;

    for (int line = 1; line <= doc->lineCount(); line++)
    {
        char *text = doc->getText(makePos(line, 0), makePos(line, doc->lineLength(line)));

        if (text == NULL)
            return false;

        bool ok = (fputs(text, file) != EOF) && (fputc('\n', file) != EOF);
        delete[] text;

        if (!ok)
            return false;
    }

    return !ferror(file);
}

char *DocumentManager::readLine(FILE *file, bool &lineWasRead) const
{
    lineWasRead = false;

    int capacity = 64;
    int length = 0;
    char *line = new char[capacity];

    int character;
    while ((character = fgetc(file)) != EOF)
    {
        lineWasRead = true;

        if (character == '\n')
            break;

        if (length + 1 >= capacity)
        {
            int newCapacity = capacity * 2;
            char *larger = new char[newCapacity];

            for (int i = 0; i < length; i++)
                larger[i] = line[i];

            delete[] line;
            line = larger;
            capacity = newCapacity;
        }

        line[length++] = (char)character;
    }

    if (!lineWasRead && length == 0)
    {
        delete[] line;
        return NULL;
    }

    // Remove a carriage return from Windows CRLF line endings.
    if (length > 0 && line[length - 1] == '\r')
        length--;

    line[length] = '\0';
    return line;
}

// Prints a prompt and reads one whole line from the keyboard.
// Used instead of scanf so that no stray newline is left in the input
// (which would break the next menu question). Returns NULL at end of input.
char *DocumentManager::promptLine(const char *prompt) const
{
    printf("%s", prompt);
    fflush(stdout);

    bool lineWasRead = false;
    return readLine(stdin, lineWasRead);
}

Document *DocumentManager::CreateDocument(const char *name)
{
    if (name == NULL || name[0] == '\0')
    {
        printf("Invalid document name.\n");
        return NULL;
    }

    if (findByName(name) != NULL)
    {
        printf("Document already exists.\n");
        return NULL;
    }

    DocumentNode *node = makeNode(name, "");

    appendNode(node);
    currentDocument = node;

    printf("Document created successfully.\n");
    return currentDocument->doc;
}

Document *DocumentManager::OpenDocument(const char *name)
{
    DocumentNode *found = findByName(name);

    if (found == NULL)
    {
        printf("Document not found.\n");
        return NULL;
    }

    currentDocument = found;
    printf("Document opened successfully.\n");
    return currentDocument->doc;
}

Document *DocumentManager::Load(const char *filename)
{
    if (filename == NULL || filename[0] == '\0')
        return NULL;

    if (findByFileName(filename) != NULL)
    {
        printf("This file is already loaded. Open it by its document name.\n");
        return NULL;
    }

    if (findByName(filename) != NULL)
    {
        printf("A document with this name already exists.\n");
        return NULL;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Could not open file.\n");
        return NULL;
    }

    DocumentNode *node = makeNode(filename, filename);

    bool lineWasRead = false;
    bool ok = true;
    bool firstLine = true;
    char *line = NULL;

    while (ok && (line = readLine(file, lineWasRead)) != NULL)
    {
        if (firstLine)
        {
            // A new Document already holds one empty line: fill it.
            ok = (node->doc->insertRaw(1, 0, line) >= 0);
            firstLine = false;
        }
        else
        {
            ok = node->doc->insertLine(node->doc->lineCount() + 1, line);
        }

        delete[] line;
    }

    if (!ok || ferror(file))
    {
        fclose(file);
        deleteNodeContents(node);
        delete node;
        printf("Error while reading file.\n");
        return NULL;
    }

    fclose(file);

    appendNode(node);
    currentDocument = node;

    printf("Document loaded successfully.\n");
    return currentDocument->doc;
}

bool DocumentManager::Save()
{
    if (currentDocument == NULL)
    {
        printf("No document is currently open.\n");
        return false;
    }

    if (currentDocument->filename == NULL ||
        currentDocument->filename[0] == '\0')
    {
        char *filename = promptLine("Enter filename to save (including .txt): ");

        if (filename == NULL || filename[0] == '\0')
        {
            delete[] filename;
            printf("Save cancelled.\n");
            return false;
        }

        bool saved = SaveAs(filename);
        delete[] filename;
        return saved;
    }

    FILE *file = fopen(currentDocument->filename, "w");
    if (file == NULL)
    {
        printf("Could not save document.\n");
        return false;
    }

    bool success = writeCurrentDocument(file);

    if (fclose(file) != 0)
        success = false;

    if (!success)
    {
        printf("Could not save document completely.\n");
        return false;
    }

    currentDocument->modified = false;
    printf("Document saved successfully.\n");
    return true;
}

bool DocumentManager::SaveAs(const char *filename)
{
    if (currentDocument == NULL || filename == NULL || filename[0] == '\0')
        return false;

    DocumentNode *sameFile = findByFileName(filename);
    if (sameFile != NULL && sameFile != currentDocument)
    {
        printf("Another document already uses this file.\n");
        return false;
    }

    bool isOwnFile = (currentDocument->filename != NULL &&
                      stringsEqual(currentDocument->filename, filename));

    if (!isOwnFile && fileExists(filename))
    {
        char *answer = promptLine("File already exists. Overwrite? (Y/N): ");

        bool yes = (answer != NULL && (answer[0] == 'Y' || answer[0] == 'y'));
        delete[] answer;

        if (!yes)
        {
            printf("Save cancelled.\n");
            return false;
        }
    }

    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Could not create file.\n");
        return false;
    }

    bool success = writeCurrentDocument(file);

    if (fclose(file) != 0)
        success = false;

    if (!success)
    {
        printf("Could not save document completely.\n");
        return false;
    }

    char *newFileName = copyString(filename);

    delete[] currentDocument->filename;

    currentDocument->filename = newFileName;
    currentDocument->modified = false;

    printf("Document saved successfully.\n");
    return true;
}

bool DocumentManager::RenameDocument(const char *newName)
{
    if (currentDocument == NULL || newName == NULL || newName[0] == '\0')
        return false;

    DocumentNode *duplicate = findByName(newName);
    if (duplicate != NULL && duplicate != currentDocument)
    {
        printf("A document with this name already exists.\n");
        return false;
    }

    char *newNameCopy = copyString(newName);

    delete[] currentDocument->name;
    currentDocument->name = newNameCopy;

    printf("Document renamed successfully.\n");
    return true;
}

bool DocumentManager::CloseDocument()
{
    if (currentDocument == NULL)
    {
        printf("No document is currently open.\n");
        return false;
    }

    if (currentDocument->modified)
    {
        if (!Save())
        {
            printf("Could not save the document. It was not closed.\n");
            return false;
        }
    }

    // The node stays in the linked list; only the "open" status is cleared.
    currentDocument = NULL;
    printf("Document closed successfully.\n");
    return true;
}

bool DocumentManager::DeleteDocument(const char *documentName)
{
    if (documentName == NULL || documentName[0] == '\0')
        return false;

    DocumentNode *previous = NULL;
    DocumentNode *temp = head;

    while (temp != NULL && !stringsEqual(temp->name, documentName))
    {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Document not found.\n");
        return false;
    }

    // Delete the physical file first. If this fails, keep the node in memory.
    if (temp->filename != NULL && temp->filename[0] != '\0')
    {
        if (remove(temp->filename) != 0)
        {
            printf("Could not delete the physical file. Document was not removed from memory.\n");
            return false;
        }
    }

    if (previous == NULL)
        head = temp->next;
    else
        previous->next = temp->next;

    if (currentDocument == temp)
        currentDocument = NULL;

    deleteNodeContents(temp);
    delete temp;

    printf("Document deleted successfully.\n");
    return true;
}

void DocumentManager::DisplayDocuments() const
{
    if (head == NULL)
    {
        printf("No documents available.\n");
        return;
    }

    DocumentNode *temp = head;
    int number = 1;

    while (temp != NULL)
    {
        printf("%d. %s", number, temp->name);

        if (temp == currentDocument)
            printf("  [CURRENT]");

        if (temp->modified)
            printf("  [MODIFIED]");

        printf("\n");

        number++;
        temp = temp->next;
    }
}

Document *DocumentManager::GetCurrentDocument()
{
    if (currentDocument == NULL)
        return NULL;

    return currentDocument->doc;
}

UndoManager *DocumentManager::GetCurrentUndo()
{
    if (currentDocument == NULL)
        return NULL;

    return currentDocument->undo;
}

bool *DocumentManager::GetModifiedFlag()
{
    if (currentDocument == NULL)
        return NULL;

    return &currentDocument->modified;
}

const char *DocumentManager::CurrentName() const
{
    if (currentDocument == NULL)
        return NULL;

    return currentDocument->name;
}

void DocumentManager::MarkModified()
{
    if (currentDocument != NULL)
        currentDocument->modified = true;
}

bool DocumentManager::Exit()
{
    DocumentNode *previous = currentDocument;

    // Check every document in the list, not only the current one.
    for (DocumentNode *temp = head; temp != NULL; temp = temp->next)
    {
        if (!temp->modified)
            continue;

        printf("The document \"%s\" has unsaved changes. Do you want to exit?\n", temp->name);

        char *choice = promptLine("S = Save and Exit, D = Discard changes and Exit, C = Cancel: ");
        char action = (choice != NULL) ? choice[0] : '\0';
        delete[] choice;

        if (action == 'C' || action == 'c' || action == '\0')
        {
            printf("Exit cancelled.\n");
            return false;       // user cancelled -> do not exit
        }

        if (action != 'S' && action != 's' && action != 'D' && action != 'd')
        {
            printf("Invalid choice. Exit cancelled.\n");
            return false;
        }

        if (action == 'D' || action == 'd')
            continue;

        // Save() works on currentDocument, so point it at this node.
        currentDocument = temp;
        bool saved = Save();
        currentDocument = previous;

        if (!saved)
            return false;       // save failed -> do not exit
    }

    return true;
}
