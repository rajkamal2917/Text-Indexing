#include "main.h"

// Save the complete database into a text file
void save_database(hash_t *arr, char *f_name)
{
    // Check whether the given filename has a .txt extension
    char *ext = strstr(f_name, ".");
    if (ext == NULL || strcmp(ext, ".txt"))
    {
        printf("Error message : Save file should be in .txt format\n");
        return;
    }

    // Open the file in write mode
    FILE *fptr = fopen(f_name, "w");
    if (fptr == NULL)
    {
        printf("Error message : Unable to open file\n");
        return;
    }

    // Traverse all 27 hash table indices
    for (int i = 0; i < 27; i++)
    {
        // Traverse the main nodes present in the current hash index
        main_node *m_temp = arr[i].link;
        while (m_temp != NULL)
        {
            // Write the beginning of a database record and its hash index
            putc('#', fptr);
            fprintf(fptr, "%d", i);
            putc(';', fptr);

            // Write the word and its total file count
            fprintf(fptr, "%s", m_temp->word);
            putc(';', fptr);
            fprintf(fptr, "%d", m_temp->file_count);
            putc(';', fptr);

            // Traverse the subnodes to write each file's word count and filename
            sub_node *s_temp = m_temp->subnode_link;
            while (s_temp != NULL)
            {
                // Write the word count and corresponding filename
                fprintf(fptr, "%d", s_temp->word_count);
                putc(';', fptr);
                fprintf(fptr, "%s", s_temp->f_name);
                putc(';', fptr);

                s_temp = s_temp->link;
            }

            // Mark the end of the current record
            putc('#', fptr);
            putc('\n', fptr);

            // Move to the next main node
            m_temp = m_temp->link;
        }
    }

    // Close the file after saving the database
    fclose(fptr);
}