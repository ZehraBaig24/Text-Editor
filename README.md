# C++ Text Editor
### Data Structures and Algorithms – CS-218
**Complex Engineering Problem (CEP)**

A console-based text editor developed in C++11 using fundamental Data Structures and Algorithms. The project provides document management, text editing, file handling, searching, replacing, and undo functionality through a menu-driven interface.

---

## Project Overview

The C++ Text Editor is designed to perform essential document editing operations while demonstrating the practical implementation of data structures from scratch.

The editor maintains documents in memory and allows users to insert, delete, search, and replace text, manage multiple documents, and undo recent editing operations.

A key objective of this project is to implement custom data structures without relying on standard library containers such as `std::vector`.

## Features

- **Document Management:** Create, open, load, list, rename, close, and delete documents.
- **Text Insertion:** Insert text at specified line and column positions, including multiline text.
- **Text Deletion:** Delete character ranges across lines or remove complete lines.
- **Search:** Find all occurrences of specified text and display their positions.
- **Replace:** Replace a single occurrence or all occurrences of matching text.
- **Undo:** Reverse the last 10 editing commands for each document.
- **File Handling:** Load text files and save documents using Save and Save As.
- **Input Validation:** Handle invalid operations safely without modifying document contents.
- **Custom Data Structures:** Implement Vector, Stack, and Linked List functionality.

## Data Structures and Algorithms

The project uses the following data structures:

| Data Structure | Application |
|---|---|
| Linked List | Manages the collection of open documents. |
| Custom Vector | Stores document lines, undo records, changes, and search positions. |
| Stack | Maintains the undo history of each document. |
| Dynamic Character Arrays | Store individual lines of text. |

### Custom Implementations

- **Vector<T>:** A dynamically resizing array implemented from scratch.
- **Stack<T>:** A custom stack used for maintaining undo history.
- **Linked List:** Manages multiple documents independently.

No `std::vector` is used in the core implementation.

## Technologies Used

- **Programming Language:** C++11
- **Core Concepts:** Object-Oriented Programming (OOP)
- **Data Structures:** Linked List, Stack, Dynamic Arrays, Custom Vector
- **File Handling:** C++ File I/O
- **Development:** C++ Compiler (GCC / MinGW)

## Project Structure

```text
Text-Editor-DSA/
│
├── docs/
│   └── Project_Report.pdf
│
├── include/
│   ├── Document.hpp
│   ├── DocumentManager.h
│   ├── commands.h
│   ├── undo_manager.h
│   ├── record.h
│   ├── stack.h
│   ├── utility.h
│   └── Vectors.hpp
│
├── src/
│   ├── main.cpp
│   ├── Document.cpp
│   ├── DocumentManager.cpp
│   ├── commands.cpp
│   ├── undo_manager.cpp
│   └── utility.cpp
│
├── tests/
│   ├── editor_tests/
│   └── fixtures/
│
└── README.md
```

## Requirements

To compile and run this project, you need:

- A C++11-compatible compiler.
- GCC / MinGW-w64 or an equivalent C++ development environment.
- All project source and header files.

## Build and Run

### 1. Clone the Repository

```bash
git clone https://github.com/ZehraBaig24/Text-Editor-DSA.git
```

### 2. Navigate to the Project Directory

```bash
cd Text-Editor-DSA
```

### 3. Compile the Project

```bash
g++ -std=c++11 -Iinclude -o texteditor src/main.cpp src/Document.cpp src/DocumentManager.cpp src/utility.cpp src/undo_manager.cpp src/commands.cpp
```

### 4. Run the Application

**Windows:**
```bash
texteditor.exe
```

**Linux / macOS:**
```bash
./texteditor
```

## How to Use

The application provides two menu-driven interfaces:

**1. Document Console**

- Create a new document.
- Open an existing document.
- Load a document from a file.
- Display the document list.
- Delete a document.
- Exit the application.

**2. Editor Console**

| Option | Operation |
|---|---|
| 1 | Display Text |
| 2 | Insert Text |
| 3 | Insert New Line |
| 4 | Delete Text Range |
| 5 | Delete Lines |
| 6 | Replace One |
| 7 | Replace All |
| 8 | Search Text |
| 9 | Undo |
| 10 | Save |
| 11 | Save As |
| 12 | Rename |
| 13 | Close Document |
| 0 | Exit |

### Input Conventions

- Line numbering starts from 1.
- Column numbering starts from 0.
- A column equal to the line length represents the end of that line.
- Use `\n` to insert a line break.
- Use `\\` to insert a backslash.
- Search and Replace All are case-sensitive and operate on one line at a time.

## Undo Functionality

The project implements an independent undo history for every document.

Key characteristics:

- Each document maintains its own undo stack.
- The history stores the 10 most recent commands.
- The oldest record is removed when the history becomes full.
- Each editing command is stored as one record.
- Complex operations such as Replace All can be reversed with a single Undo.
- Failed commands are not added to the undo history.

## Time and Space Complexity

Let:

- L = Number of lines
- k = Length of the affected line
- t = Length of inserted text
- d = Length of deleted text
- n = Total number of characters
- m = Length of search text
- c = Number of matches

| Operation | Time Complexity |
|---|---|
| Insertion (without line breaks) | O(k + t) |
| Insertion (with line breaks) | O(k + t + bL) |
| Deletion | O(d + k + L) |
| Replace One | O(k + m + r + (b+1)L) |
| Replace All | O(nm + c(k + m + r + bL)) |
| Load File / Save File | O(n + L) |

The full time and space complexity analysis is provided in the project report.

## Testing

The editor was tested using normal, boundary, and invalid input cases.

Testing covers:

- Text insertion and deletion.
- Replace One and Replace All.
- Undo operations and history limits.
- File handling and document management.
- Memory safety using AddressSanitizer and UndefinedBehaviorSanitizer.

Each test verifies the resulting document contents and checks the document again after Undo.

Test-related files and supporting fixtures are organized under the `tests/` directory.

## Limitations

- Only the 10 most recent commands can be undone.
- Redo functionality is not implemented.
- Search and Replace All operate on individual lines and are case-sensitive.
- The application uses a numbered console interface.
- Document contents are maintained in memory.
- Document management operations use a linked list, resulting in O(n) traversal in the number of documents.

## Team Members

Developed by students of NED University of Engineering & Technology, Karachi.

| Name | Roll Number |
|---|---|
| Abeer Ahmed Siddiqui | CS-25018 |
| Horia Younus | CS-25016 |
| Zehra Baig | CS-25017 |
| Zainab Khan | CS-25014 |

## Academic Information

**University:** NED University of Engineering & Technology, Karachi

**Department:** Computer Systems Engineering

**Course:** CS-218 – Data Structures and Algorithms

**Project:** Complex Engineering Problem (CEP)

**Batch:** 2025 – Fall 2026

**Language:** C++11

---

*This project was developed for academic and educational purposes as part of the CS-218 Data Structures and Algorithms course.*
