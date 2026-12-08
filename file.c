#include <stdio.h>
#include"contact.h"
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
   FILE *fp = fopen("contacts.txt","w");
   int i;

   if(fp == NULL)
   {
    printf("Unable to open the file.\n");
    return;
   }

   fprintf(fp,"Name,Phone,Email,Address\n");

   for(i=0; i < addressBook->contactCount; i++)
   {
    fprintf(fp,"%s,%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email,addressBook->contacts[i].address);
   }

   fclose(fp);

   printf("Contacts saved sucessfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook) 
{
   FILE*fp = fopen("contacts.txt","r");

   addressBook->contactCount = 0;

   if(fp ==NULL)
   {
    printf("No contacts file found.\n");
    return;
   }

   fscanf(fp, "%*[^\n]\n");
   
   while(addressBook->contactCount < MAX_CONTACTS && fscanf(fp," %[^,],%[^,],%[^,],%[^\n]",

    addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email,addressBook->contacts[addressBook->contactCount].address) == 4)

    {
        addressBook->contactCount++;
    }

    fclose(fp);

}
