# Simple Line Editor in C

## Project Description

The Simple Line Editor is a menu-driven, terminal-based text editor developed using the C programming language.

It uses a **Singly Linked List** to store and manage lines of text. Each node represents one line in the document.

## Team Members

| Name | USN |
|---|---|
| Prashanthi M | R25E1034 |

## Features

- Insert a line at a specified position.
- Delete a line using its line number.
- Display the complete document.
- Save the document to a text file.
- Load a previously saved document.
- Search for a word and display matching line numbers.
- Automatically save the document when exiting.
- Validate user input and reject invalid positions.

## Data Structure Used

**Singly Linked List**

Each node contains:

- `text[200]` – stores the line of text.
- `next` – points to the next node.

Dynamic memory allocation is used to create nodes as required.

## Project Structure

```text
LineEditor/
|
|-- main.c
|-- HELP.md
|-- README.md
|-- PaperDesign.txt
|-- document.txt
|-- editor.exe
```

## Requirements

- GCC compiler
- Visual Studio Code (or another C editor)
- Windows Terminal or PowerShell

## How to Compile

Open the terminal inside the `LineEditor` folder and run:

```bash
gcc -Wall -Wextra -std=c11 main.c -o editor.exe
```

## How to Run

On Windows PowerShell:

```powershell
.\editor.exe
```

## Sample Output

```text
===== SIMPLE LINE EDITOR =====
1. Insert Line
2. Delete Line
3. Display Document
4. Save File
5. Load File
6. Search Word
7. Exit
```

## Technologies Used

- C Programming Language
- Singly Linked List
- File Handling
- Dynamic Memory Allocation
- GCC Compiler
- Visual Studio Code

## Documentation

Refer to [HELP.md](HELP.md) for detailed instructions and usage examples for all menu options.

## Author

Developed as part of a C programming assignment.