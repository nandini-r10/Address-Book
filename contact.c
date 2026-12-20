#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include <ctype.h>
#include "file.h"

//function definition for listing of contacts
void listContacts(AddressBook *addressBook) 
{
    //checking if the addressbook is empty or not to list out the contacts 
    if (addressBook->contactCount == 0) 
    {
        printf("Address book is empty.\n");
        return;
    }

    //sorting the contacts wrt to names that is alphabetical order
    for(int k=0;k<addressBook->contactCount-1;k++)
    {
      for(int h=0;h<addressBook->contactCount-k-1;h++)
      {
        if(strcmp(addressBook->contacts[h].name,addressBook->contacts[h+1].name)>0)
        {
        Contact temp;
        temp = addressBook->contacts[h];
        addressBook->contacts[h] = addressBook->contacts[h+1];
        addressBook->contacts[h+1] = temp;
        }

      }
    }

    //printing the sorted list of contacts
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("\nName-> %s\nPhone number-> %s\nEmail_id-> %s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}

//function definition for initialization
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

//function definition for saving the contacts to file
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//function definition for creating the contact
void createContact(AddressBook *addressBook)
{
   //checking whether the addressbook is full or not 
    if (addressBook->contactCount >= 100) { 
        printf("Address book is full!\n");
        return;
    }

    int index = addressBook->contactCount;
    printf("======================\n");
    printf("Creating the contact\n");
    printf("======================\n");
    int flag = 0;

    //creating contact name by validating it
    do
    {
    printf("Enter Name: ");
    scanf(" %[^\n]", addressBook->contacts[index].name);
    flag = 0;
    for(int i=0;addressBook->contacts[index].name[i]!='\0';i++)
    {
        //name should contain only alphabets
        if(!isalpha(addressBook->contacts[index].name[i]) && 
            addressBook->contacts[index].name[i] != ' ')
          {
            flag =1;
            break;
          }
    }

    if(flag)
      printf("Invalid input name should contain only alphabets!\n");
    }while(flag);

    //creating phone number for the contact with validation
    do{
    printf("Enter mobile number: ");
    scanf(" %[^\n]", addressBook->contacts[index].phone);
    flag = 0;
    int i;

    for(i=0;addressBook->contacts[index].phone[i]!='\0';i++)
    {
      //phone number should have only digits
        if(!isdigit(addressBook->contacts[index].phone[i]))
        {
           flag =1;
           break;
        }
    }
    //phone number should not contain more than 10 digits
    if(i != 10)
    flag = 1;

    if(flag)
      printf("Invalid input phone number should contain only 10 digits!\n");
    }while(flag);
    
    //creating email for the contact
    do{
    printf("Enter email_id: ");
    scanf(" %[^\n]", addressBook->contacts[index].email); 
    int dot =0, at = 0;

    for(int i=0;addressBook->contacts[index].email[i] !='\0';i++)
    {
      //in email only one @ character should be present
      if(addressBook->contacts[index].email[i] == '@')
            at++;
      //email should contain one . character
      if(addressBook->contacts[index].email[i] == '.' )
            dot++;
      //email should not contain space
      if(addressBook->contacts[index].email[i] == ' ')
            flag = 1;
    }  

    //validating above conditions using if 
    //email should not start with character @ and . and these characters should not be present in last too
    if((at!=1) || (addressBook->contacts[index].email[0] == '@') || (dot == 0) )
      flag = 1;
    if((addressBook->contacts[index].email[strlen(addressBook->contacts[index].email) - 1] == '@') || 
       (addressBook->contacts[index].email[strlen(addressBook->contacts[index].email) - 1] == '.'))
      flag = 1;
    
    if(flag)
    printf("Invalid input\n");
    }while(flag);

    addressBook->contactCount++;
    printf("\nContact added successfully!\n");
}

//function definition for searching of the contact
void searchContact(AddressBook *addressBook) 
{
  int searchby,ret;
    printf("======================\n");
    printf("Searching the contact\n");
    printf("======================\n");
    printf("1.Search by name\n");
    printf("2.Search by number\n");
    printf("3.Search by email\n");
    printf("Enter Your Choice:");
    scanf("%d",&searchby);

  //searching contacts by name,email or phone number using switch cases
    switch(searchby)
    {
      case 1:
      char namee[30];
      printf("Enter the name to search:");
      scanf(" %[^\n]",namee);
      //first searching the user input name is present in addressbook contacts or not
      ret = searchbyname(addressBook,namee);
      if(ret==-1)
      printf("\nContact not found!!!\n");
      break;

      case 2:
      char phone[30];
      printf("Enter the phone number to search:");
      scanf(" %[^\n]",phone);
      //first searching the user input phone number is present in addressbook contacts or not
      ret= searchbyphone(addressBook,phone);
      if(ret==-1)
      printf("\nContact not found!!!\n");
      break;

      case 3:
      char email[30];
      printf("Enter the email to search:");
      scanf(" %[^\n]",email);
      //first searching the user input email is present in addressbook contacts or not
      ret = searchbyemail(addressBook,email);
      if(ret==-1)
      printf("\nContact not found!!!\n");
      break;
    }
  
}

//function definition for editing the contact
void editContact(AddressBook *addressBook)
{
	int editby,ret;
  
    printf("======================\n");
    printf("Editing the contact\n");
    printf("======================\n");
    printf("1. Edit by name\n");
    printf("2. Edit by number\n");
    printf("3. Edit by email\n");
    printf("Enter Your Choice:");
    scanf("%d",&editby);
    char sname[20];
    char sphone[10];
    char semail[20];

    char ename[20];
    char ephone[10];
    char eemail[10];
    //editing the conatcts using name , email or phone number
    switch(editby)
    {
        case 1:
        printf("Enter the name you want to edit:");
        scanf(" %[^\n]",sname);
        printf("\n");
        //first searching the user input name is present in addressbook contacts or not
        ret=searchbyname(addressBook,sname);
        //if not found then reenter 
        if(ret==-1)
        printf("\nContact that you entered for edit is not found!!!\n");
        //if found then edit the name
        else{
            printf("Enter the name for edit:");
            scanf(" %[^\n]",ename);
            //overwriting the name using strcpy
            strcpy(addressBook->contacts[ret].name,ename);
            printf("EDITED CONTACT \nName:%s\nPhone:%s\nEmail:%s\n",addressBook->contacts[ret].name,
                addressBook->contacts[ret].phone,addressBook->contacts[ret].email);
            }
        break;

        case 2:
        printf("Enter the phone number you want to edit:");
        scanf(" %[^\n]",sphone);
        //first searching the user input phone number is present in addressbook contacts or not
        ret=searchbyphone(addressBook,sphone);
        //if not found then reenter 
        if(ret==-1)
        printf("Contact that you entered for edit is not found");
        //if found then edit the phone number
         else{
            printf("Enter the phone for edit:");
            scanf(" %[^\n]",ephone);
            //overwriting the phone number using strcpy
            strcpy(addressBook->contacts[ret].phone,ephone);
            printf("EDITED CONTACT \nNamr:%s\nPhone:%s\nEmail:%s\n",addressBook->contacts[ret].name,
                addressBook->contacts[ret].phone,addressBook->contacts[ret].email);
            }
        break;

        case 3:
        printf("Enter the email you want to edit:");
        scanf(" %[^\n]",semail);
        ret=searchbyemail(addressBook,semail);
        //if not found then reenter 
        if(ret==-1)
        printf("Contact that you entered for edit is not found");
        //if found then edit the email_id
        else{
            printf("Enter the email for edit:");
            scanf(" %[^\n]",eemail);
            //overwriting the email_id using strcpy
            strcpy(addressBook->contacts[ret].email,eemail);
            printf("EDITED CONTACT \nName:%s\nPhone:%s\nEmail:%s\n",addressBook->contacts[ret].name,
                addressBook->contacts[ret].phone,addressBook->contacts[ret].email);
            }
        break;

    }
  
}

//function definition for deleting the contact
void deleteContact(AddressBook *addressBook)
{
    char dname[20];
    char dphone[10];
    char demail[20];
    int choice,ret;
    printf("======================\n");
    printf("Deleting the contact\n");
    printf("======================\n");
    printf("1. Delete by name\n");
    printf("2. Delete by phone\n");
    printf("3. Delete by email\n");
    printf("Enter the choice: ");
    scanf("%d",&choice);
    //deleting the selected contact using name,email or phone number
    switch(choice)
    {
        case 1:
        printf("Enter the name you want to delete:");
        scanf(" %[^\n]",dname);
        //first search the name is present in addressbook or not
        ret=searchbyname(addressBook,dname);
        if(ret==-1)
        printf("\nContact not found!!!\n");
        //if found then use shifting and delete that particular contact
        else
        {
            for(int i=ret;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
        }
        break;

        case 2:
        printf("Enter the phone number you want to delete:");
        scanf(" %[^\n]",dphone);
        //first search the phone number is present in addressbook or not
        ret=searchbyphone(addressBook,dphone);
        if(ret==-1)
        printf("Contact not found");
      //if found then use shifting and delete that particular contact
        else
        {
            for(int i=ret;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
        }
        break;

        case 3:
        printf("Enter the email you want to delete:");
        scanf(" %[^\n]",demail);
        //first search the email_id is present in addressbook or not
        ret=searchbyemail(addressBook,demail);
        if(ret==-1)
        printf("Contact not found");
      //if found then use shifting and delete that particular contact
        else
        {
            for(int i=ret;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i+1];
            }
            addressBook->contactCount--;
        }
        break;

    }
   
}

//function definition for search the contact by name
int searchbyname(AddressBook *addressBook,char namee[])
{
  
  for(int i=0;i<addressBook->contactCount;i++)
  {
    //comparing the user input name with addressbook contacts name
    if(strcasecmp(addressBook->contacts[i].name,namee)==0)
    {
      printf("%s\n%s\n%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
      return i;
    }
  }
  return -1;
}

//function definition for search the contact by phone number
int searchbyphone(AddressBook *addressBook, char phone[])
{
  for(int i=0;i<addressBook->contactCount;i++)
  {
     //comparing the user input phone number with addressbook contacts phone number
    if(strcasecmp(addressBook->contacts[i].phone,phone)==0)
    {
      printf("%s\n%s\n%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
      return i;
    }
  }
  return -1;
}

//function definition for search the contact by email
int searchbyemail(AddressBook *addressBook,char email[])
{
  
  for(int i=0;i<addressBook->contactCount;i++)
  {
     //comparing the user input email with addressbook conatcts email
    if(strcasecmp(addressBook->contacts[i].email,email)==0)
    {
      printf("%s\n%s\n%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
      return i;
    }
  }
  return -1;
}