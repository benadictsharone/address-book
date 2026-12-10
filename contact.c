#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"
void swap(Contact *contact1,Contact *contact2)
{
    Contact temp = *contact1;
    *contact1 = *contact2;
    *contact2 = temp;
}
void listContacts(AddressBook *addressBook) 
{
    // Check if there are any contacts to display
    if(addressBook->contactcount == 0)
    {
        printf("No contacts to display.\n");
        return;
    }
    int n;
    // Sort contacts by name using bubble sort comparing each character of the name
    for(int i=0;i < addressBook->contactcount-1;i++)
    {
        for(int j = 0;j < addressBook->contactcount-1-i;j++)
        {
            n = 0;

            while(addressBook->contacts[j].name[n] == addressBook->contacts[j + 1].name[n] && addressBook->contacts[j].name[n] != '\0')
            {
                n++;
            }
            if(addressBook->contacts[j].name[n] > addressBook->contacts[j + 1].name[n])
            {
                swap(&addressBook->contacts[j],&addressBook->contacts[j + 1]);
            }
        }
    }
    // Display the sorted contacts
    int i = 0;
    printf("\nNumber of available Contacts : %d\n",addressBook->contactcount);
    printf("List of Contacts:\n");
    for(i = 0;i<addressBook->contactcount;i++)
     printf("%d) %s, %s, %s\n", i+1, addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactcount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char *str)
{  
    // Check if the name is empty
    if(str[0] == '\0')
    {
        return 0;
    }
    // Check if the name contains at least one letter and only contains letters, spaces, or dots
    int hasLetter = 0;
    for(int i = 0; str[i] != '\0'; i++)
    {
        if((str[i] >= 'A' && str[i] <= 'Z') ||
           (str[i] >= 'a' && str[i] <= 'z'))
        {
            hasLetter = 1;
        }
        else if(str[i] != ' ' && str[i] != '.')
        {
            return 0;
        }
    }
    // If the name does not contain any letters, return 0
    if(hasLetter == 0)
    {
        return 0;
    }

    return 1;
}
int indices[100];
int search_by_name(AddressBook *addressBook,int indices[])
{
    char str[50];
    printf("Enter the name to be searched : ");
    scanf(" %[^\n]",str);
    int count = 0;
    // Search for contacts whose names contain the input string (case-insensitive)
    for(int i = 0;i < addressBook->contactcount;i++)
    {
        if(strcasestr(addressBook->contacts[i].name,str)!=NULL)
        {
            indices[count] = i;
            count++;
        }
    }
    // If no matches are found, return -1
    if(count == 0)
    {
        printf("No name found with matching characters\n");printf("-1");
        return -1;
    }
    // Check if there is only one match
    if(count == 1)
    {
        int option;
        printf("Match Found\n");
        printf("%s %s %s\n",addressBook->contacts[indices[0]].name,addressBook->contacts[indices[0]].phone,addressBook->contacts[indices[0]].email);

        printf("Is this the required contact? Yes(1)/No(0) : ");
        scanf("%d",&option);
        if(option == 1)
        {
            return indices[0];
        }
        else
        {
            return -1;
        }
    }
    // If there are multiple matches, asks the user to select the required contact
    else
    {
        int option;
match:        printf("Multiple Matches Found\nSelect the required name\n");
        for(int i = 0;i < count;i++)
        {
            printf("%d) %s  %s  %s\n",i+1,addressBook->contacts[indices[i]].name,addressBook->contacts[indices[i]].phone,addressBook->contacts[indices[i]].email);
        }
        scanf("%d",&option);
        if(option >= 1 && option <= count)
        {
            printf("%d\n",indices[option-1]);
            return indices[option-1];
        }
        else
        {
            printf("Invalid choice");
            goto match;
        }

    }


}

int search_by_phone(AddressBook *addressBook)
{
    char str[20];

    printf("Enter the number to be searched : ");
    scanf(" %[^\n]", str);
    for(int i = 0; i < addressBook->contactcount; i++)
    {

        // Compare the input number with each contact's phone number
        if(strcmp(addressBook->contacts[i].phone, str) == 0)
        {
            int option;
            printf("Match Found\n");
            printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("Is this the required contact? Yes(1)/No(0) : ");
            scanf("%d", &option);
            if(option == 1)
            {
                return i;
            }
            else
            {
                return -1;
            }
        }
    }
    printf("No contact found with this number\n");
    return -1;
}

int search_by_mail(AddressBook *addressBook)
{
    char str[50];
    printf("Enter the mail-id to be searched : ");
    scanf(" %[^\n]", str);
    for(int i = 0; i < addressBook->contactcount; i++)
    {
        // Compare the input mail-id with each contact's email
        if(strcmp(addressBook->contacts[i].email, str) == 0)
        {
            int option;
            printf("Match Found\n");
            printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            printf("Is this the required contact? Yes(1)/No(0) : ");
            scanf("%d", &option);
            if(option == 1)
            {
                return i;
            }
            else
            {
                return -1;
            }
        }
    }
    printf("No contact found with this mail-id\n");
    return -1;
}


int validate_number(char *str, AddressBook *addressBook, int currentIndex)
{
    // Check if the number has exactly 10 digits
    if(strlen(str) != 10)
    {
        return 0;
    }
    // Check if all characters in the number are digits
    for(int i = 0; i < 10; i++)
    {
        if(str[i] < '0' || str[i] > '9')
        {
            return -1;
        }
    }
    // Check if the number is already present in the address book (excluding the current index)
    for(int i = 0; i < addressBook->contactcount; i++)
    {
        if(i!=currentIndex && strcmp(str, addressBook->contacts[i].phone) == 0)
        {
            return -2;
        }
    }

    return 1;
}

int validate_mail(char *str, AddressBook *addressBook, int currentIndex)
{
    int len = strlen(str);
    // Check if the mail-id has at least 6 characters
    if(len < 6)
    {
        return 0;
    }
    // Check if the first character is a digit, '@', or '.'
    if((str[0] >= '0' && str[0] <= '9') || str[0] == '@' || str[0] == '.')
    {
        return 0;
    }

    int ac = 0;
    
    for(int i = 0; str[i] != '\0'; i++)
    {
        // Check if the character is valid (lowercase letter, digit, '@', or '.')
        if(!((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= '0' && str[i] <= '9') || str[i] == '@' || str[i] == '.'))
        {
            return 0;
        }

        // Check for invalid placements of '@' and '.' in the mail-id
        
        if(str[i] == '@')
        {
            ac++;

            if(i == 0 || str[i + 1] == '\0')
            {
                return 0;
            }
        }
        // Check for consecutive dots or invalid placement of '@' and '.'
        if(str[i] == '.' && str[i + 1] == '.')
        {
            return 0;
        }
        // Check for invalid placement of '@' and '.'
        if(str[i] == '@' && str[i + 1] == '.')
        {
            return 0;
        }
    }

    if(ac != 1)
    {
        return 0;
    }
    // Check if the mail-id ends with ".com"
    if(len < 4 || strcmp(&str[len - 4], ".com") != 0)
    {
        return 0;
    }
    // Check if the mail-id is already present in the address book (excluding the current index)
    for(int i = 0; i < addressBook->contactcount; i++)
    {
        if(i != currentIndex &&
           strcmp(str, addressBook->contacts[i].email) == 0)
        {
            return -1;
        }
    }

    return 1;
}




void createContact(AddressBook *addressBook)
{
    // Check if the address book is full
    if(addressBook->contactcount >= MAX_CONTACTS)
    {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }   
    char str1[50], str2[20], str3[50];
    int res;
    printf("Enter the name : ");
    scanf(" %[^\n]", str1);
    res = validate_name(str1);
    while(res == 0)
    {
        printf("Invalid Name\nContains numbers or special characters\nRe-enter the name : ");
        scanf(" %[^\n]", str1);
        res = validate_name(str1);
    }

    printf("Enter the number : ");
    scanf(" %[^\n]", str2);
    res = validate_number(str2, addressBook, -1);
    while(res != 1)
    {
        if(res == 0)
        {
            printf("Must contain 10 digits\n");
        }
        else if(res == -1)
        {
            printf("Must contain only digits\n");
        }
        else if(res == -2)
        {
            printf("Number is already present\n");
        }
        printf("Re-enter the number : ");
        scanf(" %[^\n]", str2);
        res = validate_number(str2,addressBook,-1);
    }

    printf("Enter the mail-id : ");
    scanf(" %[^\n]", str3);
    res = validate_mail(str3,addressBook,-1);
    while(res != 1)
    {
        if(res == -1)
        {
            printf("mail-id Already present\n");
        }
        else
        {
            printf("Invalid mail-id\n");
        }
        printf("Re-enter the mail-id : ");
        scanf(" %[^\n]", str3);
        res = validate_mail(str3,addressBook,-1);
    }




    int ind = addressBook->contactcount;
    strcpy(addressBook->contacts[ind].name, str1);
    strcpy(addressBook->contacts[ind].phone, str2);
    strcpy(addressBook->contacts[ind].email, str3);

    addressBook->contactcount++;

}

int searchContact(AddressBook *addressBook) 
{
    if(addressBook->contactcount == 0) 
    {
        printf("No contacts available to search.\n");
        return -1;
    }
    int choice;
    printf("\nSearch Contact\n");
    printf("1 . Search by Name\n2 . Search by Phone\n3 . Search by Mail-id\n4 . Exit\nEnter your choice : ");
    scanf("%d", &choice);
    switch(choice)
    {
        case 1:
            return search_by_name(addressBook,indices);

        case 2:
            return search_by_phone(addressBook);

        case 3:
            return search_by_mail(addressBook);

        case 4:
            return -1;

        default:
            printf("Invalid choice\n");
            return -1;
    }

}

void editContact(AddressBook *addressBook)
{
    int option,ind;
    ind = searchContact(addressBook);
    // If the contact is not found or the operation is cancelled, return
    if(ind == -1)
    {
        printf("Contact not found or operation cancelled.\n");
        return;
    }

    printf("\nEnter the field to be edited\n1 . Name\n2 . Phone\n3 . Mail-id\n4 . Exit\nEnter your choice : ");
    scanf("%d",&option);

    char str[50];
    int res;
    
    switch(option)
    {
        case 1:
        printf("Enter the new name : ");
        scanf(" %[^\n]", str);
        res = validate_name(str);
        while(res == 0)
        {
            printf("Invalid Name\nRe-enter the name : ");
            scanf(" %[^\n]", str);
            res = validate_name(str);
        }
        strcpy(addressBook->contacts[ind].name, str);
        printf("Name updated successfully.\n");
        break;

        case 2:
        printf("Enter the new number : ");
        scanf(" %[^\n]", str);
        res = validate_number(str, addressBook,ind);
        while(res != 1)
    {
        if(res == 0)
        {
            printf("Must contain 10 digits\n");
        }
        else if(res == -1)
        {
            printf("Must contain only digits\n");
        }
        else if(res == -2)
        {
            printf("Number is already present\n");
        }
        printf("Re-enter the number : ");
        scanf(" %[^\n]", str);
        res = validate_number(str,addressBook,ind);
        strcpy(addressBook->contacts[ind].phone, str);
        printf("Phone number updated successfully.\n");
        break;

        case 3:
        printf("Enter the new mail-id : ");
        scanf(" %[^\n]", str);
        res = validate_mail(str, addressBook, ind);
        while(res != 1)
        {
            if(res == -1)
            {
                printf("Mail-id Already present\n");
            }
            else
            {
                printf("Invalid Mail-id\n");
            }

            printf("Re-enter the mail-id : ");
            scanf(" %[^\n]", str);

            res = validate_mail(str, addressBook, ind);
        }
        strcpy(addressBook->contacts[ind].email, str);
        printf("Mail-id updated successfully.\n");
        break;

        default:
        printf("Invalid choice.\n");
        break;

        }
    }
}
void deleteContact(AddressBook *addressBook)
{
	int option,ind;

    ind = searchContact(addressBook);

    if(ind == -1)
    {
        printf("Contact not found or operation cancelled.\n");
        return;
    }

    printf("Are you sure you want to delete this contact\nYes(1)/No(0) : ");
    scanf("%d",&option);
    if(option == 1)
    {
        for(int i = ind;i < addressBook->contactcount-1;i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i+1];
        }
        addressBook->contactcount--;
        printf("Contact deleted successfully\n");
    }
    else return;

}
