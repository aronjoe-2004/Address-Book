#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"



int validateName(char *name) //contact name validation
{
    int i=0;
    while(name[i]!='\0')
    {
        if(!isalpha(name[i]) && name[i]!=' ')
        {
            return 0;
        }
        i++;
    }
    return 1;
}


int validatePhone(char *phone) //phone number validation
{
    int i = 0;

    while(phone[i] != '\0')
    {
        if(phone[i] < '0' || phone[i] > '9')     // One of these being TRUE means the character is invalid; both FALSE means it is valid
        {
            return 0;
        }

        i++;
    }

    if(i != 10)
    {
        return 0;
    }

    return 1;
}

int isUniquePhone(AddressBook *addressBook,char*phone)     //unique phone number
{
  int i=0;

  while(i<addressBook -> contactCount)
  {
    if(strcmp(addressBook->contacts[i].phone,phone)==0)
    {
        return 0;
    }
    i++;
  }
  return 1;
}




int validateEmail(char*email)  //email validation
{
    int i=0;
    int length =0;
    
    while(email[i]!='\0')
    {
        if(!((email[i]>='a' && email[i]<='z') || (email[i]>='0' && email[i]<='9') || email[i]=='@' || email[i]=='.'))  //check if the current charcter is small,letter,@ or . 
        {
            return 0;
        }
        i++;
        length++;
    }

    if(length < 6)            //minimum email length
    {
        return 0;
    }
    return 1;
}

int isUniqueEmail(AddressBook *addressBook,char*email)  //email uniqueness
{
    int i=0;

    while(i<addressBook->contactCount)
    {
       if(strcmp(addressBook->contacts[i].email,email)==0)  //compare each email with current email if equal return 0
       {
        return 0;
       }
       i++;
    }
    return 1;
}


int validateAddress(char*address)  //address validation
{
    int i=0;
    int length =0;

    while(address[i] !='\0')
    {
        if(!((address[i] >='a' && address[i] <='z') ||
        (address[i] >='A' && address[i] <='Z') || 
        (address[i] >='0' && address[i] <='9') ||
        address[i] == ' ' ||
        address[i] == ',' ||
        address[i] == '.' ||
        address[i] == '/'))
        {
            return 0;
        }
        i++;
        length++;
        }
        if(length<5)         //minimum address length 
        {
            return 0;
        }
        return 1;
    }

