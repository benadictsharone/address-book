#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactcount; 
} AddressBook;

void swap(Contact *contact1,Contact *contact2);
void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
int validate_name(char *str);


int search_by_name(AddressBook *addressBook,int indices[]);
int search_by_phone(AddressBook *addressBook);
int search_by_mail(AddressBook *addressBook);

#endif
