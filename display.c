#include "main.h"
void display_database(hash_t *arr)
{
    printf("\n---------------------------------------------------------------------\n");
    printf("%-6s  %-15s%-12s     %-20s %-10s\n","Index", "Word", "FileCount", "f_name", "WordCount");
    printf("---------------------------------------------------------------------\n");

    for (int i = 0; i < 27; i++) // loop through hash table indices
    {
        if (arr[i].link != NULL) // check if index has any data
        {
            main_node *m_temp = arr[i].link; // point to first main node (word node)

            while (m_temp != NULL) // traverse all main nodes in this index
            {
                sub_node *s_temp = m_temp->subnode_link; // point to sub_node list

                int flag = 1; // flag to print main data only once

                while (s_temp != NULL) // traverse all sub_nodes
                {
                    if (flag) // first file entry for this word
                    {
                        printf("%d\t%s\t\t%d\t\t%s\t\t\t%d\n",
                               i, m_temp->word, m_temp->file_count, s_temp->f_name, s_temp->word_count);
                        flag = 0; // reset flag after first print
                    }
                    else // remaining file entries
                    {
                        printf("\t\t\t\t\t%s\t\t\t%d\n",
                               s_temp->f_name, s_temp->word_count); // print only file info
                    }
                    s_temp = s_temp->link; // move to link sub_node
                }

                printf("\n");
                m_temp = m_temp->link; // move to link main node
            }
        }
    }
}
