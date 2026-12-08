#include <stdio.h>
#include "contact.h"

int main()
{
    int choice;
    AddressBook addressBook;

    initialize(&addressBook);

    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1)
{
    printf("Invalid input. Please enter a number from 1 to 7.\n");
    while(getchar() != '\n');
    continue;
}

        switch(choice)
        {
            case 1:
                createContact(&addressBook);
                break;

            case 2:
                searchContact(&addressBook);
                break;

            case 3:
                editContact(&addressBook);
                break;

            case 4:
                deleteContact(&addressBook);
                break;

            case 5:
            {
                int sortChoice;

                do
                {
                    printf("\nSort contacts by:\n");
                    printf("1. Name\n");
                    printf("2. Phone\n");
                    printf("3. Email\n");
                    printf("Enter your choice: ");
                    scanf("%d", &sortChoice);

                    if(sortChoice < 1 || sortChoice > 3)
                    {
                        printf("Invalid choice. Please enter 1, 2 or 3.\n");
                    }

                } while(sortChoice < 1 || sortChoice > 3);

                listContacts(&addressBook, sortChoice);
                break;
            }

            case 6:
                saveContactsToFile(&addressBook);
                break;

            case 7:
                saveAndExit(&addressBook);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while(choice != 7);

    return 0;
}