#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    if (addressBook->contactCount == 0)
    {
        printf("No contacts to display.\n");
        return;
    }
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = i + 1; j < addressBook->contactCount; j++)
        {
            int compare = 0;
            if (sortCriteria == 1)
            {
                compare = strcasecmp(addressBook->contacts[i].name, addressBook->contacts[j].name);
                if (compare > 0) 
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            } 
            else if (sortCriteria == 2)
            {
                compare = strcasecmp(addressBook->contacts[i].email, addressBook->contacts[j].email);
                if (compare > 0) 
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
            else if (sortCriteria == 3) 
            {
                compare = strcasecmp(addressBook->contacts[i].phone, addressBook->contacts[j].phone);
                if (compare > 0) 
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
    }

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        printf("Contact %d:\n", i + 1);
        printf("Name: %s\n", addressBook->contacts[i].name);
        printf("Email: %s\n", addressBook->contacts[i].email);
        printf("Phone: %s\n", addressBook->contacts[i].phone);
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validatename(char *name)
{
    for (int i = 0; i < strlen(name); i++)
    {
        if (!isalpha(name[i]) && name[i] != ' ')
        {
            printf("Invalid input\n");
            return 0;
        }
    }
    return 1;
}

int validateemail(char *email)
{
    int at = 0, dot = 0;
    int len = strlen(email);

    if (len == 0)
    {
        printf("Invalid input: Empty email\n");
        return 0; 
    }

    for (int i = 0; i < len; i++)
    {
        if (email[i] == '@')
        {
            at++;
        }
        else if (email[i] == '.')
        {
            dot++;
        }
    }

    if (at != 1)
    {
        printf("Invalid input: Must contain exactly one '@'\n");
        return 0;
    }

    char *at_ptr = strchr(email, '@');
    if (at_ptr == NULL)
    {
        printf("Invalid input: '@' is missing\n");
        return 0;
    }

    char username[50] = {0}, domain[50] = {0};
    strncpy(username, email, at_ptr - email);
    username[at_ptr - email] = '\0';
    strcpy(domain, at_ptr + 1);

    for (int i = 0; i < strlen(username); i++)
    {
        if (!islower(username[i])) 
        {
            printf("Invalid input: Username must be lowercase\n");
            return 0;
        }
    }

    if (strcmp(domain, "gmail.com") != 0)
    {
        printf("Invalid input: Domain must be 'gmail.com'\n");
        return 0;
    }

    return 1; 
}
int validatephone(char *ph)
{
    int len = strlen(ph);
    if (len != 10)
    {
        printf("Invalid input\n");
        return 0;
    }
    for (int i = 0; i < len; i++)
    {
        if (!isdigit(ph[i])) 
        {
            printf("Invalid input\n");
            return 0;
        }
    }
    return 1;
}

void createContact(AddressBook *addressBook) 
{
    char name[50], email[50], ph[20];

     if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Maximum contact limit reached.\n");
        return;
    }

    do {
        printf("Enter the name:\n ");
        scanf(" %[^\n]", name);
    } while (!validatename(name));  
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);

    do {
        printf("Enter the Email.ID:\n ");
        scanf(" %[^\n]", email);
    } while (!validateemail(email));  
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    do {
        printf("Enter the Phone Number:\n");
        scanf(" %[^\n]", ph);
    } while (!validatephone(ph));  
    strcpy(addressBook->contacts[addressBook->contactCount].phone, ph);

    addressBook->contactCount++;
    printf("Contact Saved Successfully\n");
}

void searchContact(AddressBook *addressBook) 
{
    char searchTerm[50];
    int found = 0, num;

    printf("Search Contacts by:\n1. Name\n2. Email\n3. Phone\nEnter your choice: ");
    scanf("%d", &num);
    getchar();

    printf("Enter the search term: ");
    fgets(searchTerm, 50, stdin);
    searchTerm[strcspn(searchTerm, "\n")] = 0; 
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int match = 0;
        switch (num) 
        {
            case 1:
                match = strstr(addressBook->contacts[i].name, searchTerm) != NULL;
                break;
            case 2:
                match = strstr(addressBook->contacts[i].email, searchTerm) != NULL;
                break;
            case 3:
                match = strstr(addressBook->contacts[i].phone, searchTerm) != NULL;
                break;
            default:
                printf("Invalid choice. Please enter 1, 2, or 3.\n");
                return;
        }

        if (match) 
        {
            printf("Contact found:\n");
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Email.ID: %s\n", addressBook->contacts[i].email);
            printf("PhoneNumber: %s\n", addressBook->contacts[i].phone);
            found = 1;
        }
    }

    if (!found) 
    {
        printf("No contact found with the given details.\n");
    }
}

void editContact(AddressBook *addressBook) 
{
    char searchTerm[50];
    int num;

    printf("Edit the contact:\n1.Name\n2.Email.ID\n3.Phone No.\nEnter the choice: ");
    scanf("%d", &num);
    getchar();

    printf("Enter the current value to be edited: ");
    fgets(searchTerm, 50, stdin);
    searchTerm[strcspn(searchTerm, "\n")] = 0; 

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int match = 0;
        switch (num) 
        {
            case 1:
                match = strcmp(addressBook->contacts[i].name, searchTerm) == 0;
                break;
            case 2:
                match = strcmp(addressBook->contacts[i].email, searchTerm) == 0;
                break;
            case 3:
                match = strcmp(addressBook->contacts[i].phone, searchTerm) == 0;
                break;
            default:
                printf("Invalid choice\n");
                return;
        }

        if (match) 
        {
            printf("Editing contact: %s\n", searchTerm);
            printf("Enter new value: ");
            char newValue[50];
            fgets(newValue, 50, stdin);
            newValue[strcspn(newValue, "\n")] = 0; 

            if (validatename(newValue)) 
            {
                switch (num) 
                {
                    case 1:
                        strcpy(addressBook->contacts[i].name, newValue);
                        break;
                    case 2:
                        strcpy(addressBook->contacts[i].email, newValue);
                        break;
                    case 3:
                        strcpy(addressBook->contacts[i].phone, newValue);
                        break;
                }
                printf("Contact edited successfully.\n");
                return;
            } 
            else 
            {
                printf("Invalid input.\n");
                return;
            }
        }
    }

    printf("Contact not found.\n");
}

void deleteContact(AddressBook *addressBook) 
{
    char searchTerm[50];
    int choice, contactFound = 0;

    printf("Delete the contact by\n1.Name\n2.Email.ID\n3.Phone No.\nEnter the Choice: ");
    scanf("%d", &choice);

    printf("Enter the search term to be deleted: ");
    scanf(" %[^\n]", searchTerm);

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int match = 0;
        switch (choice) 
        {
            case 1:
                match = strcmp(addressBook->contacts[i].name, searchTerm) == 0;
                break;
            case 2:
                match = strcmp(addressBook->contacts[i].email, searchTerm) == 0;
                break;
            case 3:
                match = strcmp(addressBook->contacts[i].phone, searchTerm) == 0;
                break;
            default:
                printf("Invalid choice\n");
                return;
        }

        if (match) 
        {
            contactFound = 1;
            printf("Deleting contact: %s\n", addressBook->contacts[i].name);
            for (int j = i; j < addressBook->contactCount - 1; j++) 
            {
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }
            addressBook->contactCount--;
            i--; 
        }
    }

    if (contactFound) 
    {
        printf("Contact(s) deleted successfully.\n");
    } 
    else
    {
        printf("No matching contact found.\n");
    }
}
