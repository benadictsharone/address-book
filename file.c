#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fptr = fopen("contacts.csv", "w");
    if (fptr == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    // Write the content of the address book to the file in CSV format
    fprintf(fptr,"#%d\n",addressBook->contactcount);
    for (int i = 0; i < addressBook->contactcount; i++) {
        fprintf(fptr,"%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fptr);
}
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.csv", "r");

    if(fptr == NULL)
    {
        printf("No existing contacts file found. Starting with an empty address book.\n");
        return;
    }
    // Read the content of the file and populate the address book
    fscanf(fptr,"#%d\n",&addressBook->contactcount);
    if(addressBook->contactcount < 0 || addressBook->contactcount > MAX_CONTACTS)
    {
        printf("Invalid number of contacts in file.\n");
        fclose(fptr);
        return;
    }
    for (int i = 0; i < addressBook->contactcount; i++) {
        fscanf(fptr," %[^,],%[^,],%[^\n]", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fptr);
}
