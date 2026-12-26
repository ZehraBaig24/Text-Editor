#ifndef DOCUMENTMANAGER_H
#define DOCUMENTMANAGER_H

#include <stdio.h>
#include "Document.hpp"
#include "undo_manager.h"

// The manager keeps a linked list of open documents.
// Each node owns ONE Document (the text) and ONE UndoManager (its own history),
// so switching between documents never mixes their undo histories.
class DocumentManager
{
private:
    struct DocumentNode
    {
        char *name;
        char *filename;
        Document *doc;
        UndoManager *undo;
        bool modified;
        DocumentNode *next;

        DocumentNode() : name(NULL), filename(NULL), doc(NULL), undo(NULL), modified(false), next(NULL) {}

    private:
        // A node owns its strings and objects, so copying it would free them twice.
        DocumentNode(const DocumentNode &);
        DocumentNode &operator=(const DocumentNode &);
    };

    DocumentNode *head;
    DocumentNode *currentDocument;

    int stringLength(const char *text) const;
    bool stringsEqual(const char *first, const char *second) const;
    char *copyString(const char *text) const;

    DocumentNode *findByName(const char *name) const;
    DocumentNode *findByFileName(const char *filename) const;
    DocumentNode *makeNode(const char *name, const char *filename) const;
    void appendNode(DocumentNode *node);
    void deleteNodeContents(DocumentNode *node);
    bool writeCurrentDocument(FILE *file) const;
    char *readLine(FILE *file, bool &lineWasRead) const;
    char *promptLine(const char *prompt) const;   // prints prompt, reads one full line from the keyboard
    bool fileExists(const char *filename) const;

    // The manager owns the list, so copying it would free every node twice.
    DocumentManager(const DocumentManager &);
    DocumentManager &operator=(const DocumentManager &);

public:
    DocumentManager();
    ~DocumentManager();

    Document *CreateDocument(const char *name);
    Document *OpenDocument(const char *name);
    Document *Load(const char *filename);

    bool Save();
    bool SaveAs(const char *filename);
    bool RenameDocument(const char *newName);

    bool CloseDocument();
    bool DeleteDocument(const char *documentName);

    void DisplayDocuments() const;

    // Access to the current document (NULL when no document is open).
    Document *GetCurrentDocument();
    UndoManager *GetCurrentUndo();
    bool *GetModifiedFlag();               // pass *GetModifiedFlag() to the cmd... functions
    const char *CurrentName() const;       // NULL when no document is open
    void MarkModified();

    bool Exit();
};

#endif
