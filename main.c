#include "main.h"
#include "common.h"

int main(int argc, char *argv[])
{
    int choice;
    int u_flag = 0, c_flag = 0;
    char word[30], f_name[30], u_name[30];
    Slist *m_head = NULL;

    // Validate command-line arguments
    if (argc < 2)
    {
        printf("Error message : Atleast one file should exist\n");
        return FAILURE;
    }

    validate_args(argc, argv, &m_head);

    // Initialize the hash table
    hash_t arr[27];
    create_hash(arr);

    do
    {
        printf("1.Create database\n2.Display database\n3.Search database\n4.Update database\n5.Save database\n6.Exit\n");
        printf("Enter the choices\n");

        // Handle invalid menu input
        if ((scanf("%d", &choice)) != 1)
        {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice)
        {
        case 1:
        {
            // Create database only once
            if (c_flag == 0)
            {
                if (u_flag == 0)
                    create_hash(arr);

                create_database(m_head, arr);
                printf("\nCreate database successfully done\n\n");
                c_flag = 1;
            }
            else
            {
                printf("Error message : Already created\n\n");
            }
            break;
        }

        case 2:
        {
            // Display the existing database
            display_database(arr);
            printf("\nDisplay database successfully done\n\n");
            break;
        }

        case 3:
        {
            // Search for a word in the database
            printf("Enter the word :");
            scanf("%s", word);
            search_database(arr, word);

            break;
        }

        case 4:
        {
            // Update database only if it is neither created nor updated
            if (u_flag == 0 && c_flag == 0)
            {
                printf("Enter the filename for backup : ");
                scanf("%s", u_name);
                update_database(&m_head, u_name, arr);
                printf("Update database successfully done\n\n");
                u_flag = 1;
            }
            else if (c_flag)
                printf("Error message : Cannot update after create\n\n");

            else
                printf("Error message : Already updated\n\n");

            break;
        }

        case 5:
        {
            // Save the current database into a backup file
            printf("Enter the filename to save :");
            scanf("%s", f_name);
            save_database(arr, f_name);
            printf("Save databse successfully done\n\n");
            break;
        }

        case 6:
        {
            // Exit the application
            printf("Exit successfully\n");
            break;
        }

        default:
        {
            printf("Error message : Invalid choice ,please try again\n\n");
            break;
        }
        }
    } while (choice != 6);
}