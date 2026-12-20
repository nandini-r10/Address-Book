#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
  //opening the contact.csv file with write mode
  FILE *fptr = fopen("contact.csv","w");
  //checking if the file pointer is pointing to NULL address or not
  if(fptr == NULL)
  {
    printf("File cannot be opened");
  return;
  }

  //printing all contacts to csv file
  for(int i=0;i<addressBook->contactCount;i++)
  {
    fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,
        addressBook->contacts[i].phone,
        addressBook->contacts[i].email);
  }
  fclose(fptr);
  
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    //opening csv file with read mode to load contacts
    FILE *fptr = fopen("contact.csv","r");
    //checking if the file pointer is pointing to NULL address or not
    if(fptr == NULL)
    return;

    //reading all contacts and loading to csv file
    while(fscanf(fptr,"%[^,],%[^,],%[^\n]\n", 
        addressBook->contacts[addressBook->contactCount].name,
        addressBook->contacts[addressBook->contactCount].phone,
        addressBook->contacts[addressBook->contactCount].email)==3)
        {
            addressBook->contactCount++;
        }
        fclose(fptr);
}


