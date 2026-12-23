#include "main.h"
#include "common.h"

// Create the database by reading words from all valid input files
void create_database(Slist *head, hash_t *arr)
{
    Slist *temp = head;
    char ch[30];
    int index;

    // Traverse the linked list containing input filenames
    while (temp != NULL)
    {
        // Open the current file in read mode
        FILE *fptr = fopen(temp->f_name, "r");
        if (fptr == NULL)
        {
            printf("Error message : Unable to open the file\n");
            return;
        }

        // Read each word from the current file
        while (fscanf(fptr, "%s", ch) != EOF)
        {
            // Allocate and initialize a new main node
            main_node *m_newnode = malloc(sizeof(main_node));
            strcpy(m_newnode->word, ch);
            m_newnode->file_count = 1;
            m_newnode->subnode_link = NULL;
            m_newnode->link = NULL;

            // Allocate and initialize a new subnode for the current file
            sub_node *s_newnode = malloc(sizeof(sub_node));
            strcpy(s_newnode->f_name, temp->f_name);
            s_newnode->word_count = 1;
            s_newnode->link = NULL;
            
            // Calculate the hash index using the first character of the word
            index = tolower((unsigned char)ch[0]) - 'a';
            

            // If the hash index is empty, insert the new main node
            if (arr[index].link == NULL)
            {
                arr[index].link = m_newnode;
                (arr[index].link)->subnode_link = s_newnode;
            }

            // Check whether the word matches the first main node
            else if (strcmp((arr[index].link)->word, ch) == 0) // first node
            {
                // Traverse the subnodes of the matching word
                sub_node *s_temp = (arr[index].link)->subnode_link;
                while (s_temp != NULL)
                {
                    // If the file already exists, increment its word count
                    if (strcmp(s_temp->f_name, temp->f_name) == 0)
                    {
                        s_temp->word_count++;
                        break;
                    }
                    else
                    {
                        // If this is the last subnode, append a new file entry
                        if (s_temp->link == NULL)
                        {
                            (arr[index].link)->file_count++;
                            s_temp->link = s_newnode;
                            break;
                        }
                    }
                    s_temp = s_temp->link;
                }
            }

            // If only one main node exists and the word is different, append it
            else if (arr[index].link->link == NULL)
            {
                arr[index].link->link = m_newnode;
                arr[index].link->link->subnode_link = s_newnode;
            }
            else
            {
                // Traverse the remaining main nodes in the hash index
                main_node *m_temp = arr[index].link->link;

                while (m_temp != NULL) // second node onwards
                {
                    sub_node *s_temp = m_temp->subnode_link;

                    // Check whether the current main node contains the word
                    if (strcmp(m_temp->word, ch) == 0)
                    {
                        // Traverse the subnodes of the matching word
                        while (s_temp != NULL)
                        {
                            // If the file already exists, increment its word count
                            if (strcmp(s_temp->f_name, temp->f_name) == 0)
                            {
                                s_temp->word_count++;
                                break;
                            }
                            else
                            {
                                // If this is the last subnode, append a new file entry
                                if (s_temp->link == NULL)
                                {
                                    m_temp->file_count++;
                                    s_temp->link = s_newnode;
                                    break;
                                }
                            }
                            s_temp = s_temp->link;
                        }
                        break;
                    }

                    // If the word is not found and this is the last main node, append it
                    else if (m_temp->link == NULL)
                    {
                        m_temp->link = m_newnode;
                        m_temp->link->subnode_link = s_newnode;
                        break;
                    }

                    m_temp = m_temp->link;
                }
            }
        }

        // Move to the next filename in the input linked list
        temp = temp->link;
    }
}