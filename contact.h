#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

//creating struct for contact creation
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

//creating struct for addressbook where array of contacts are present with contact count
typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

//function declarations
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
int searchbyname(AddressBook *addressBook,char *);
int searchbyphone(AddressBook *addressBook,char *);
int searchbyemail(AddressBook *addressBook,char *);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);


#endif
