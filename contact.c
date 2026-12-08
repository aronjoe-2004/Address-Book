#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>


void displayHeader()
{
    printf("\n");
    printf("================================================================================================================\n");
    printf("                                                   ADDRESS BOOK\n");
    printf("================================================================================================================\n");
    printf("%-5s %-20s %-15s %-30s %-30s\n",
           "No.", "Name", "Phone", "Email", "Address");
    printf("----------------------------------------------------------------------------------------------------------------\n");
}

void displayContact(Contact *contact, int number)
{
    printf("%-5d %-20s %-15s %-30s %-30s\n",
           number,
           contact->name,
           contact->phone,
           contact->email,
           contact->address);
}
    
void initialize(AddressBook *addressBook) {
    loadContactsFromFile(addressBook);
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is full.\n");
        return;
    }

    Contact newContact;

    do
    {
        printf("Enter the name : ");
        scanf(" %[^\n]", newContact.name);

        if(!validateName(newContact.name))
        {
            printf("Invalid name. Please enter again.\n");
        }

    } while(!validateName(newContact.name));


    do
    {
        printf("Enter the phone number : ");
        scanf("%s", newContact.phone);

        if(!validatePhone(newContact.phone))
        {
            printf("Invalid phone number. Please enter again.\n");
        }
        else if(!isUniquePhone(addressBook, newContact.phone))
        {
            printf("Phone number already exists. Please enter again.\n");
        }

    } while(!validatePhone(newContact.phone) ||
            !isUniquePhone(addressBook, newContact.phone));


    do
    {
        printf("Enter the email : ");
        scanf("%s", newContact.email);

        if(!validateEmail(newContact.email))
        {
            printf("Invalid email. Please enter again.\n");
        }
        else if(!isUniqueEmail(addressBook, newContact.email))
        {
            printf("Email already exists. Please enter again.\n");
        }

    } while(!validateEmail(newContact.email) ||
            !isUniqueEmail(addressBook, newContact.email));


    do
    {
        printf("Enter the address : ");
        scanf(" %[^\n]", newContact.address);

        if(!validateAddress(newContact.address))
        {
            printf("Invalid address. Please enter again.\n");
        }

    } while(!validateAddress(newContact.address));


    addressBook->contacts[addressBook->contactCount] = newContact;
    addressBook->contactCount++;

    printf("Contact added successfully.\n");
}

void listContacts(AddressBook *addressBook,int sortCriteria)
{
    int i,j;
    Contact temp;

    for(i=0;i<addressBook->contactCount-1;i++)
    {
        for(j=i+1;j<addressBook->contactCount;j++)
        {
            if(sortCriteria == 1)
            {
                if(strcmp(addressBook->contacts[i].name,addressBook->contacts[j].name)>0)
                {
                    temp=addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
            else if(sortCriteria == 2)
            {
                if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone) > 0)
                {
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i]=addressBook->contacts[j];
                    addressBook->contacts[j]=temp;
                }
            }
            else if(sortCriteria == 3)
            {
                if(strcmp(addressBook->contacts[i].email,addressBook->contacts[j].email) > 0)
                {
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i]=addressBook->contacts[j];
                    addressBook->contacts[j]=temp;
                }
            }
        }
    }
     
    displayHeader();

    for(i=0;i<addressBook->contactCount;i++)
    {
        displayContact(&addressBook->contacts[i],i+1);
    }
}

void searchContact(AddressBook *addressBook) 
{
   int searchChoice;
   char searchValue[100];
   int i;
   int found=0;
   int resultNumber = 0;

   do
   {
    printf("\nSearch contact by :\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d",&searchChoice);

    if(searchChoice < 1 || searchChoice > 3)
    {
        printf("Invalid choice. Please enter 1, 2, or 3.\n");
    }

   }while(searchChoice < 1 || searchChoice > 3);


   printf("Enter search value : ");
   scanf(" %[^\n]",searchValue);

   for(i=0;i<addressBook->contactCount;i++)
   {
    if(searchChoice == 1)
    {
        if(strcasestr(addressBook->contacts[i].name,searchValue)!=NULL)
        {
            if(found == 0)
            {
                displayHeader();
            }

            found = 1;
            resultNumber++;

            displayContact(&addressBook->contacts[i], resultNumber);
        }
    }

  else if(searchChoice ==2)
  {
    if(strcmp(addressBook->contacts[i].phone,searchValue)==0)
    {
        if(found ==0)
        {
            displayHeader();
        }

        found=1;
        resultNumber++;

        displayContact(&addressBook->contacts[i], resultNumber);
    }
  }

  else if(searchChoice == 3)
  {
    if(strcmp(addressBook->contacts[i].email,searchValue)==0)
    {
        if(found == 0)
        {
            displayHeader();
        }

        found = 1;
        resultNumber++;

        displayContact(&addressBook -> contacts[i], resultNumber);
    }
  }
 }

 if (found == 0)
 {
    printf("Contact not found.\n");
 }

}

void editContact(AddressBook *addressBook)
{
	int SearchChoice;
    char searchValue[100];
    int i;
    int foundCount = 0;
    int selectedContact;
    int matchIndex[MAX_CONTACTS];

    do
    {
        printf("\nSearch contact to edit by : \n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("Enter your choice : ");
        scanf("%d",&SearchChoice);

        if(SearchChoice < 1 || SearchChoice > 3)
        {
            printf("Invalid choice. Please enter 1, 2, 3.\n");
        }

    }while(SearchChoice < 1 || SearchChoice > 3);

    printf("Enter search value : ");
    scanf(" %[^\n]",searchValue);

    for (i=0; i<addressBook->contactCount; i++)
    {
        if(SearchChoice == 1)
        {
            if(strcasestr(addressBook->contacts[i].name, searchValue)!=NULL)
            {
                matchIndex[foundCount]=i;

                printf("%d . %s| %s | %s | %s\n", foundCount+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email,addressBook->contacts[i].address);
                
                foundCount++;
            }
        }

        else if(SearchChoice == 2)
        {
            if(strcmp(addressBook->contacts[i].phone ,searchValue)==0)
            {
                matchIndex[foundCount] = i;

                printf("%d .%s | %s | %s | %s\n",foundCount + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email,addressBook->contacts[i].address);

                foundCount++;
            }
        }

        else if(SearchChoice == 3)
        {
            if(strcmp(addressBook->contacts[i].email, searchValue) == 0)
            {
                matchIndex[foundCount]=i;

                printf("%d.%s | %s | %s |%s\n",foundCount + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone,addressBook->contacts[i].email,addressBook->contacts[i].address);

                foundCount ++;

            }
        }   
    }

    if(foundCount == 0)
    {
        printf("No matching contact found.\n");
        return;
    }

    if(foundCount > 1)
    {
        do
        {
            printf("Select contact to edit : ");
            scanf("%d",&selectedContact);

            if(selectedContact < 1 || selectedContact > foundCount)
            {
               printf("Inavlid choice. Please try again.\n");
            }

        } while (selectedContact < 1 || selectedContact > foundCount);
        
    }
    else
    {
        selectedContact = 1;
    }

    i = matchIndex[selectedContact - 1];

    printf("\nCurrent contact details : \n");
    printf("Name : %s\n",addressBook->contacts[i].name);
    printf("Phone : %s\n",addressBook->contacts[i].phone);
    printf("Email : %s\n",addressBook->contacts[i].email);
    printf("Address : %s\n",addressBook->contacts[i].address); 

    int editChoice;

    do
    {
        printf("\nWhat do u want to edit?\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("4. Address\n");
        printf("Enter your choice : ");
        scanf("%d",&editChoice);

        if(editChoice < 1 || editChoice > 4)
        {
            printf("Inavlid choice. Please enter 1, 2, 3, or 4.\n");
        }

    } while (editChoice < 1 || editChoice > 4);


    if(editChoice == 1)
    {
        char newName[100];

        do
        {
            printf("Enter your name : ");
            scanf(" %[^\n]",newName);

            if(!validateName(newName))
            {
                printf("Inavlid name. Please enter again.\n");
            }

        } while (!validateName(newName));

        strcpy(addressBook->contacts[i].name,newName);

    }

    else if (editChoice == 2)
    {
        char newPhone[100];

        do
        {
            printf("Enter new phone number : ");
            scanf("%s",newPhone);

            if(!validatePhone(newPhone))
            {
                printf("Invalid phone number. Please enter again.\n");
            }
            else if(!isUniquePhone(addressBook, newPhone) && strcmp(addressBook->contacts[i].phone ,newPhone) !=0)
            {
                printf("Phone number already exists. Please enter again.\n");
            }

        } while (!validatePhone(newPhone) || (!isUniquePhone(addressBook, newPhone) && strcmp(addressBook->contacts[i].phone, newPhone) !=0));

        strcpy(addressBook->contacts[i].phone, newPhone);
            
        }

        else if(editChoice == 3)
        {
            char newEmail[100];

            do
            {
                printf("Enter new email : ");
                scanf("%s",newEmail);

                if(!validateEmail(newEmail))
                {
                    printf("Invalid email.Please enter again.\n");
                }
                else if (!isUniqueEmail(addressBook, newEmail) && strcmp(addressBook->contacts[i].email, newEmail) !=0)
                {
                    printf("Email already exists. Please enter again.\n");
                }
            } while (!validateEmail(newEmail) || (!isUniqueEmail(addressBook, newEmail) && strcmp(addressBook->contacts[i].email, newEmail) !=0));

            strcpy(addressBook -> contacts[i].email, newEmail);   
        }

        else if(editChoice == 4)
        {
            char newAddress[100];

            do
            {
                printf("Enter new address : ");
                scanf(" %[^\n]",newAddress);

                if(!validateAddress(newAddress))
                {
                    printf("Inavlid address. Please enter again.\n");
                }

            } while (!validateAddress(newAddress));

            strcpy(addressBook ->contacts[i].address,newAddress);

        }

        printf("Contacted updated successfully.\n");
        
    }

void deleteContact(AddressBook *addressBook)
{
    int searchChoice;
    char searchValue[100];
    int i;
    int foundCount = 0;
    int selectedContact;
    int matchIndex[MAX_CONTACTS];
    char confirm;

    do
    {
        printf("\nSearch contact to delete by :\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("Enter your choice : ");
        scanf("%d", &searchChoice);

        if(searchChoice < 1 || searchChoice > 3)
        {
            printf("Invalid choice. Please enter 1, 2, or 3.\n");
        }

    } while(searchChoice < 1 || searchChoice > 3);

    printf("Enter search value : ");
    scanf(" %[^\n]", searchValue);

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(searchChoice == 1)
        {
            if(strcasestr(addressBook->contacts[i].name, searchValue) != NULL)
            {
                matchIndex[foundCount] = i;
                foundCount++;
            }
        }
        else if(searchChoice == 2)
        {
            if(strcmp(addressBook->contacts[i].phone, searchValue) == 0)
            {
                matchIndex[foundCount] = i;
                foundCount++;
            }
        }
        else
        {
            if(strcmp(addressBook->contacts[i].email, searchValue) == 0)
            {
                matchIndex[foundCount] = i;
                foundCount++;
            }
        }
    }

    if(foundCount == 0)
    {
        printf("No matching contact found.\n");
        return;
    }

    displayHeader();

    for(i = 0; i < foundCount; i++)
    {
        displayContact(&addressBook->contacts[matchIndex[i]], i + 1);
    }

    if(foundCount > 1)
    {
        do
        {
            printf("\nSelect contact to delete : ");
            scanf("%d", &selectedContact);

            if(selectedContact < 1 || selectedContact > foundCount)
            {
                printf("Invalid choice. Please try again.\n");
            }

        } while(selectedContact < 1 || selectedContact > foundCount);
    }
    else
    {
        selectedContact = 1;
    }

    i = matchIndex[selectedContact - 1];

    printf("\nContact to be deleted :\n");
    displayContact(&addressBook->contacts[i], 1);

    printf("\nDo you want to delete this contact? (y/n) : ");
    scanf(" %c", &confirm);

    if(confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled.\n");
        return;
    }

    for(int j = i; j < addressBook->contactCount - 1; j++)
    {
        addressBook->contacts[j] = addressBook->contacts[j + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully.\n");
}