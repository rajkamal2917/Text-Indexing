#include "main.h"
#include "common.h"

void update_database(Slist **head, char *f_name, hash_t *arr)
{
    // Validate the backup file extension
    char *ext = strstr(f_name, ".");
    if (ext == NULL || (strcmp(ext, ".txt")))
    {
        printf("Error messege : File should contain '.txt' \n");
        return;
    }

    // Open the backup file in read mode
    FILE *fptr = fopen(f_name, "r");
    if (fptr == NULL)
    {
        printf("Error messege : Unable to open the file\n");
        return;
    }

    // Check whether the file starts with '#'
    if (fgetc(fptr) != '#')
    {
        printf("Error message : file should contain '#' at start\n");
        return;
    }

    // Check whether the file ends with '#'
    fseek(fptr, -2, SEEK_END);

    if ((fgetc(fptr)) != '#')
    {
        printf("Error message : file should contain '#' at end\n");
        return;
    }

    rewind(fptr);

    char buffer[200];
    char *token;
    int index = 0;

    // Read each record from the backup file
    while (fgets(buffer, sizeof(buffer), fptr) != NULL)
    {
        // Remove the newline character from the buffer
        buffer[strcspn(buffer, "\n")] = '\0';

        // Extract the index and word information
        token = strtok(buffer, ";");
        sscanf(token, "#%d", &index);

        main_node *m_newnode = malloc(sizeof(main_node));

        token = strtok(NULL, ";");
        strcpy(m_newnode->word, token);

        token = strtok(NULL, ";");
        m_newnode->file_count = atoi(token);

        m_newnode->subnode_link = NULL;
        m_newnode->link = NULL;

        // Extract file count and corresponding filename details
        for (int i = 0; i < m_newnode->file_count; i++)
        {
            sub_node *s_newnode = malloc(sizeof(sub_node));

            token = strtok(NULL, ";");
            s_newnode->word_count = atoi(token);

            token = strtok(NULL, ";");
            strcpy(s_newnode->f_name, token);

            // Remove the filename from the pending file list
            check_linked_list(s_newnode->f_name, head);

            s_newnode->link = NULL;

            // Insert the subnode into the main node's subnode list
            if (m_newnode->subnode_link == NULL)
            {
                m_newnode->subnode_link = s_newnode;
            }
            else
            {
                sub_node *s_temp = m_newnode->subnode_link;

                while (s_temp->link != NULL)
                {
                    s_temp = s_temp->link;
                }

                s_temp->link = s_newnode;
            }
        }

        // Insert the main node into the corresponding hash index
        if (arr[index].link == NULL)
        {
            arr[index].link = m_newnode;
        }
        else
        {
            main_node *m_temp = arr[index].link;

            while (m_temp->link != NULL)
            {
                m_temp = m_temp->link;
            }

            m_temp->link = m_newnode;
        }
    }
}