
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_LINE 200
#define FILE_NAME "document.txt"

struct Node
{
    char text[MAX_LINE];
    struct Node *next;
};

struct Node *head = NULL;

/* Read a complete line of input */
void readLine(char *buffer, int size, const char *prompt)
{
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    size_t len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    else
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Clear extra input */
        }
    }
}

/* Read and validate an integer */
int readInteger(const char *prompt, int *value)
{
    char input[100];
    char *end;

    readLine(input, sizeof(input), prompt);

    errno = 0;
    long number = strtol(input, &end, 10);

    while (isspace((unsigned char)*end))
    {
        end++;
    }

    if (input[0] == '\0' || *end != '\0' ||
        errno == ERANGE || number < 1 || number > 2147483647L)
    {
        printf("Invalid input! Enter a positive integer.\n");
        return 0;
    }

    *value = (int)number;
    return 1;
}

/* Count the number of lines */
int countLines(void)
{
    struct Node *temp = head;
    int count = 0;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

/* Free all nodes in a list */
void freeList(struct Node *start)
{
    struct Node *temp;

    while (start != NULL)
    {
        temp = start;
        start = start->next;
        free(temp);
    }
}

/* Insert a line at a given position */
void insertLine(void)
{
    struct Node *newNode, *temp;
    int position, i;

    if (!readInteger("Enter position: ", &position))
    {
        return;
    }

    if (position > countLines() + 1)
    {
        printf("Invalid position! Position must be between 1 and %d.\n",
               countLines() + 1);
        return;
    }

    newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    readLine(newNode->text, MAX_LINE, "Enter the line of text: ");

    newNode->next = NULL;

    if (position == 1)
    {
        newNode->next = head;
        head = newNode;
    }
    else
    {
        temp = head;

        for (i = 1; i < position - 1; i++)
        {
            temp = temp->next;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    printf("Line inserted successfully!\n");
}

/* Delete a line at a given position */
void deleteLine(void)
{
    struct Node *temp, *prev = NULL;
    int position, i;

    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    if (!readInteger("Enter line number to delete: ", &position))
    {
        return;
    }

    if (position > countLines())
    {
        printf("Invalid position! Line does not exist.\n");
        return;
    }

    temp = head;

    if (position == 1)
    {
        head = head->next;
        free(temp);
    }
    else
    {
        for (i = 1; i < position; i++)
        {
            prev = temp;
            temp = temp->next;
        }

        prev->next = temp->next;
        free(temp);
    }

    printf("Line deleted successfully!\n");
}

/* Display all lines */
void displayLines(void)
{
    struct Node *temp = head;
    int lineNumber = 1;

    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("\n----- DOCUMENT -----\n");

    while (temp != NULL)
    {
        printf("%d. %s\n", lineNumber, temp->text);
        temp = temp->next;
        lineNumber++;
    }
}

/* Save document to a file */
void saveFile(void)
{
    struct Node *temp = head;
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL)
    {
        printf("Unable to save file!\n");
        return;
    }

    while (temp != NULL)
    {
        if (fprintf(fp, "%s\n", temp->text) < 0)
        {
            printf("Error while writing to file!\n");
            fclose(fp);
            return;
        }

        temp = temp->next;
    }

    if (fclose(fp) != 0)
    {
        printf("Error closing the file!\n");
        return;
    }

    printf("File saved successfully!\n");
}

/* Load document from a file */
void loadFile(void)
{
    FILE *fp = fopen(FILE_NAME, "r");
    struct Node *newHead = NULL;
    struct Node *tail = NULL;
    struct Node *newNode;
    char line[MAX_LINE];

    if (fp == NULL)
    {
        printf("No saved file found!\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        newNode = malloc(sizeof(struct Node));

        if (newNode == NULL)
        {
            printf("Memory allocation failed!\n");
            freeList(newHead);
            fclose(fp);
            return;
        }

        line[strcspn(line, "\n")] = '\0';
        strcpy(newNode->text, line);
        newNode->next = NULL;

        if (newHead == NULL)
        {
            newHead = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    if (ferror(fp))
    {
        printf("Error reading file!\n");
        freeList(newHead);
        fclose(fp);
        return;
    }

    fclose(fp);

    freeList(head);
    head = newHead;

    printf("File loaded successfully!\n");
}

/* Search for a word */
void searchLine(void)
{
    struct Node *temp = head;
    char word[MAX_LINE];
    int lineNumber = 1;
    int found = 0;

    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    readLine(word, sizeof(word), "Enter word to search: ");

    if (strlen(word) == 0)
    {
        printf("Please enter a word to search!\n");
        return;
    }

    while (temp != NULL)
    {
        if (strstr(temp->text, word) != NULL)
        {
            printf("Word found in line %d\n", lineNumber);
            found = 1;
        }

        temp = temp->next;
        lineNumber++;
    }

    if (!found)
    {
        printf("Word not found!\n");
    }
}

/* Main function */
int main(void)
{
    int choice;

    loadFile();

    do
    {
        printf("\n===== SIMPLE LINE EDITOR =====\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save File\n");
        printf("5. Load File\n");
        printf("6. Search Word\n");
        printf("7. Exit\n");

        if (!readInteger("Enter your choice: ", &choice))
        {
            continue;
        }

        switch (choice)
        {
            case 1:
                insertLine();
                break;

            case 2:
                deleteLine();
                break;

            case 3:
                displayLines();
                break;

            case 4:
                saveFile();
                break;

            case 5:
                loadFile();
                break;

            case 6:
                searchLine();
                break;

            case 7:
                saveFile();
                printf("Exiting Line Editor...\n");
                break;

            default:
                printf("Invalid choice! Enter a number from 1 to 7.\n");
        }

    } while (choice != 7);

    freeList(head);
    head = NULL;

    return 0;
}
