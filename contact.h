#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
    char address[100];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);
void saveAndExit(AddressBook *AddressBook);

int validateName(char *name);
int validatePhone(char *phone);
int isUniquePhone(AddressBook *addressBook, char *phone);
int validateEmail(char *email);
int isUniqueEmail(AddressBook *addressBook, char *email);
int validateAddress(char *address);

#endif
