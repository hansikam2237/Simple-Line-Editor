# HELP - Simple Line Editor

## About the Project
The Simple Line Editor is a terminal-based application developed using the C programming language. It uses a **Singly Linked List** to store and manage lines of text.

## How to Compile and Run

1. Open the project folder in VS Code.
2. Open the terminal.
3. Navigate to the project folder:

   ```bash
   cd LineEditor
   ```

4. Compile the program:

   ```bash
   gcc main.c -o editor
   ```

5. Run the program:

   **Windows:**
   ```powershell
   .\editor.exe
   ```

## Menu Options

| Option | Function | Description |
|---|---|---|
| 1 | Insert Line | Inserts a new line at a specified position. |
| 2 | Delete Line | Deletes a line using its line number. |
| 3 | Display Document | Displays all lines in the document. |
| 4 | Save File | Saves the document into `document.txt`. |
| 5 | Load File | Loads the saved document from `document.txt`. |
| 6 | Search Word | Searches for a word and displays the matching line numbers. |
| 7 | Exit | Saves the document and exits the program. |

## Important Notes

- Line positions start from 1.
- Enter a valid position when inserting or deleting lines.
- The program stores each line in a separate linked-list node.
- The saved document is stored in `document.txt` in the current working directory.
- Search is case-sensitive. For example, `Hello` and `hello` are treated differently.

## Technologies Used

- C Programming Language
- Singly Linked List
- VS Code
- GCC Compiler

## Author
Developed as part of a C programming assignment.