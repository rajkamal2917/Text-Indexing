#include "main.h"

// Insert a new filename at the end of the linked list
void insert_last(Slist **head, char *fname)
{
    Slist *newnode = malloc(sizeof(Slist));
    if(newnode== NULL)
    {
        printf("Error message : Unable to create memory\n");
        return;
    }
    strcpy(newnode->f_name, fname);
    newnode->link = NULL;

    if (*head == NULL)
    {
        *head = newnode;
        return;
    }

    Slist *temp = *head;
    while (temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = newnode;
}

// Validate command-line arguments and maintain valid filenames in the linked list
void validate_args(int argc, char *argv[], Slist **head)
{
    char *ext;
    int flag=0;
    for (int i = 1; i < argc; i++)
    {
        flag=0;
        // Check whether the file has a .txt extension
        ext = strstr(argv[i], ".");
        if (ext == NULL || strcmp(ext, ".txt"))
        {
            printf("Error message : %s file should be in txt format\n",argv[i]);
            continue;
        }

        // Check for duplicate filenames in command-line arguments
        for (int j = 1; j < i; j++)
        {
            if (strcmp(argv[j], argv[i]) == 0)
            {
                printf("Error message : Duplicate file found \n");
                flag=1;
                break;
            }
        }
        if(flag)
            continue;

        // Check whether the file exists and can be opened
        FILE *fptr = fopen(argv[i], "r");
        if (fptr == NULL)
        {
            printf("Error message : Unable to open %s file\n",argv[i]);
            continue;
        }

        // Check whether the file is empty
        fseek(fptr, 0, SEEK_END);
        if (ftell(fptr) == 0)
        {
            printf("Error message : %s file is empty\n",argv[i]);
            fclose(fptr);
            continue;
        }

        // Reset file position and insert the valid filename into the list
        fseek(fptr, 0, SEEK_SET);
        insert_last(head, argv[i]);
        fclose(fptr);
    }
    
}

// Initialize all 27 hash table indices
void create_hash(hash_t arr[])
{
    for (int i = 0; i < 27; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
}

// Remove a filename from the linked list after processing it
void check_linked_list(char *f_name, Slist **head)
{
    Slist *temp = *head;

    if (*head == NULL)
    {
        return;
    }

    // Check whether the first node contains the given filename
    if (strcmp(f_name, temp->f_name) == 0)
    {
        *head = temp->link;
        free(temp);
        return;
    }

    // Search for the filename in the remaining nodes
    Slist *prev = temp;
    temp = temp->link;

    while (temp != NULL)
    {
        if (strcmp(f_name, temp->f_name) == 0)
        {
            prev->link = temp->link;
            free(temp);
            return;
        }

        prev = temp;
        temp = temp->link;
    }
}