#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
    char text[200];
    struct Node *next;
};

struct Node *head = NULL;

void insertLine()
{
    struct Node *newNode, *temp;
    int position, i = 1;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter the line of text: ");
    getchar();
    fgets(newNode->text, 200, stdin);

    newNode->text[strcspn(newNode->text, "\n")] = '\0';

    printf("Enter position: ");
    scanf("%d", &position);

    if (position < 1)
{
    printf("Invalid position!\n");
    free(newNode);
    return;
}

    newNode->next = NULL;

    if (position == 1)
    {
        newNode->next = head;
        head = newNode;
    }
    else
    {
        temp = head;

        while (temp != NULL && i < position - 1)
        {
            temp = temp->next;
            i++;
        }

        if (temp == NULL)
        {
            printf("Invalid position!\n");
            free(newNode);
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    printf("Line inserted successfully!\n");
}

void deleteLine()
{
    struct Node *temp, *prev;
    int position, i = 1;

    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("Enter line number to delete: ");
    scanf("%d", &position);

    if (position == 1)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
    else
    {
        temp = head;

        while (temp != NULL && i < position)
        {
            prev = temp;
            temp = temp->next;
            i++;
        }

        if (temp == NULL)
        {
            printf("Invalid position!\n");
            return;
        }

        prev->next = temp->next;
        free(temp);
    }

    printf("Line deleted successfully!\n");
}

void displayLines()
{
    struct Node *temp;
    int lineNumber = 1;

    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    temp = head;

    printf("\n----- DOCUMENT -----\n");

    while (temp != NULL)
    {
        printf("%d. %s\n", lineNumber, temp->text);
        temp = temp->next;
        lineNumber++;
    }
}

void saveFile()
{
    struct Node *temp;
    FILE *fp;

    fp = fopen("document.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save file!\n");
        return;
    }

    temp = head;

    while (temp != NULL)
    {
        fprintf(fp, "%s\n", temp->text);
        temp = temp->next;
    }

    fclose(fp);

    printf("File saved successfully!\n");
}

void loadFile()
{
    FILE *fp;
    struct Node *newNode, *temp;
    char line[200];

        struct Node *current;

    while (head != NULL)
    {
        current = head;
        head = head->next;
        free(current);
    }

    fp = fopen("document.txt", "r");

    if (fp == NULL)
    {
        printf("No saved file found!\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        newNode = (struct Node *)malloc(sizeof(struct Node));

        if (newNode == NULL)
        {
            printf("Memory allocation failed!\n");
            fclose(fp);
            return;
        }

        strcpy(newNode->text, line);
        newNode->text[strcspn(newNode->text, "\n")] = '\0';
        newNode->next = NULL;

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newNode;
        }
    }

    fclose(fp);

    printf("File loaded successfully!\n");
}

void searchLine()
{
    struct Node *temp;
    char word[200];
    int lineNumber = 1, found = 0;

    if (head == NULL)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("Enter word to search: ");
    getchar();
    fgets(word, sizeof(word), stdin);

    word[strcspn(word, "\n")] = '\0';

    if (strlen(word) == 0)
{
    printf("Please enter a word to search!\n");
    return;
}

    temp = head;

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

int main()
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

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
{
    printf("Invalid input! Enter a number.\n");

    while (getchar() != '\n');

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
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}