#include <stdio.h>
#include "file.h"


void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.txt", "w");
    if (fptr == NULL)
    {
        printf("Unable to open file for saving contacts.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].email,addressBook->contacts[i].phone);
    }

    fclose(fptr);
    printf("Contacts saved successfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.txt", "r");
    if (fptr == NULL)
    {
        printf("No existing contacts found.\n");
        return;
    }

    addressBook->contactCount = 0;
    while (fscanf(fptr, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].email,addressBook->contacts[addressBook->contactCount].phone) == 3)
    {
        addressBook->contactCount++;
    }

    fclose(fptr);
    printf("Contacts loaded successfully.\n");
}
