#include "main.h"

// Search for a given word in the hash table
void search_database(hash_t *arr, char *word)
{
    int flag = 0;

    // Calculate the hash index using the first character of the word
    int index = word[0] - 'a';

    // Get the first main node from the corresponding hash index
    main_node *m_temp = arr[index].link;

    // Check whether the hash index contains any main nodes
    if (arr[index].link != NULL)
    {
        // Traverse the main nodes at the calculated hash index
        while (m_temp != NULL)
        {
            // Get the first subnode of the current main node
            sub_node *s_temp = m_temp->subnode_link;

            // Compare the current database word with the search word
            if (strcmp(m_temp->word, word) == 0)
            {
                flag = 1;

                // Display the total number of files containing the word
                printf("\nWord %s present in %d files\n",
                       m_temp->word, m_temp->file_count);

                // Traverse the subnodes to display file-wise word counts
                while (s_temp != NULL)
                {
                    printf("\nIn %s ,%s present %d times\n\n",
                           s_temp->f_name, m_temp->word, s_temp->word_count);

                    s_temp = s_temp->link;
                }
                break;
            }

            // Move to the next main node
            m_temp = m_temp->link;
        }
    }

    // Display an error if the word was not found
    if (flag == 0)
        printf("\nError message : Word not present in the database\n\n");
}