# HELP - Simple Line Editor

## About the Project

The Simple Line Editor is a terminal-based application developed using the C programming language. It uses a **Singly Linked List** to store and manage lines of text.

## How to Compile and Run

1. Open the project folder in VS Code.
2. Open the terminal.
3. Compile the program:

   ```bash
   gcc -Wall -Wextra -std=c11 main.c -o editor.exe
   ```

4. Run the program in Windows PowerShell:

   ```powershell
   .\editor.exe
   ```

## Menu Options and Usage Examples

### 1. Insert Line
Inserts a new line at the specified position.

**Example:**
```text
Enter your choice: 1
Enter position: 2
Enter the line of text: Welcome to C programming
Line inserted successfully!
```

### 2. Delete Line
Deletes a line using its line number.

**Example:**
```text
Enter your choice: 2
Enter line number to delete: 2
Line deleted successfully!
```

### 3. Display Document
Displays all the lines currently stored in the document.

**Example:**
```text
Enter your choice: 3

----- DOCUMENT -----
1. Hello World
2. Welcome to C programming
```

### 4. Save File
Saves the document into `document.txt`.

**Example:**
```text
Enter your choice: 4
File saved successfully!
```

### 5. Load File
Loads the previously saved document from `document.txt`.

**Example:**
```text
Enter your choice: 5
File loaded successfully!
```

### 6. Search Word
Searches for a word and displays the line numbers containing it.

**Example:**
```text
Enter your choice: 6
Enter word to search: Hello
Word found in line 1
```

### 7. Exit
Saves the document automatically and exits the program.

**Example:**
```text
Enter your choice: 7
File saved successfully!
Exiting Simple Line Editor...
```

## Important Notes

- Line positions start from 1.
- When inserting, the valid position is from 1 to the current number of lines plus 1.
- When deleting, enter an existing line number.
- Invalid or non-numeric input is rejected.
- Each line is stored in a separate linked-list node.
- The saved document is stored in `document.txt` in the current working directory.
- Search is case-sensitive. For example, `Hello` and `hello` are treated differently.

## Technologies Used

- C Programming Language
- Singly Linked List
- VS Code
- GCC Compiler

## Author

Developed as part of a C programming assignment.