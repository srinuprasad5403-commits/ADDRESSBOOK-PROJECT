#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>


struct Contact{
    char name[50];
    char phone[15];
    char email[50];
};

struct AddressBook {
    struct Contact contacts[100];
    int contactCount;
    int index_record[100];
    int ir_size;
};

void add_contact(struct AddressBook *addressBook);
void search_contact(struct AddressBook *addressBook);
void edit_contact(struct AddressBook *addressBook);
void delete_contact(struct AddressBook *addressBook);
void contacts_list(struct AddressBook *addressBook);
int validate_mobile(char mobile[],struct AddressBook *addressBook,int flag);
int validate_mail(char mail[], struct AddressBook *addressBook,int flag);
void searchContact(struct AddressBook *addressBook, int choice);
void editContact(struct AddressBook *addressBook, int choice);
void save_files(struct AddressBook *addressBook);   
void load_files(struct AddressBook *addressBook);
#endif
