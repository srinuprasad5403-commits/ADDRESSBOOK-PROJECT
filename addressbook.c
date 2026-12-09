#include "addressbook.h"
#include<string.h>
#include<ctype.h>
void add_contact(struct AddressBook *addressBook)
{
    int flag = 0;
  char mobile[15];
  char mail[50];
  printf("Enter the name : ");
  scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
  while(1)
  {
  printf("Enter contact number: ");
   scanf(" %[^\n]",mobile);
    if(validate_mobile(mobile,addressBook,flag))
     {
        strcpy(addressBook->contacts[addressBook->contactCount].phone,mobile);
        break;
     }
  }
 while(1)
  {
  printf("Enter contact Email: ");
   scanf(" %[^\n]",mail);
    if(validate_mail(mail,addressBook,0))
     {
        strcpy(addressBook->contacts[addressBook->contactCount].email,mail);
        break;
     }
  }
  addressBook->contactCount++;
}
int validate_mobile(char mobile[],struct AddressBook *addressBook,int flag)
{
    if((strlen(mobile)!=10))//length of file
    {
        printf("Enter the valid number(length of number should be 10) \n:");
        return 0;
    }
    for(int i=0;i<strlen(mobile);i++)
    {
    if((!isdigit(mobile[i])))//checking for digits
    {
        printf("Error:The number contains aplhabets or special characters.\n");
        return 0;
    }
}
if(mobile[0] < '6' || mobile[0] > '9')  
{
    printf("Error:The number should start with 6 - 9.\n");
    return 0;
}
if(flag==0)//for duplicates
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
      if(strcmp(mobile,addressBook->contacts[i].phone)==0)
      {
        printf("Entered contact is already exists.\n");
        return 0;
    }
    }  
}
return 1;

}
int validate_mail(char mail[], struct AddressBook *addressBook,int flag)
{
    int len=strlen(mail); 

    if (mail[0]=='@'||len<5||mail[len-1]=='@')//we have to check whether the mail having @ at first and last position 
    {
        printf("Error: Email cannot start or end with '@' and must be valid.\n");
        return 0;
    }

    if (strchr(mail, '@') == NULL)//and it should contain @.
    {
        printf("Error: Email must contain '@'.\n");
        return 0;
    }
    for (int i = 0; i < len; i++)
    {
        if((isalpha(mail[i])))
        mail[i] = tolower(mail[i]);//converting the upper case to lower case.
    }
    if (strcmp(&mail[len - 4], ".com") != 0)//checking whether the last four positions having .com or not. 
    {
        printf("Error: Email must end with '.com'.\n");
        return 0;
    }
    if (strcmp(&mail[len-5],"@.com")==0)
    {
        printf("Error: Email must have a company or org domain.\n");
        return 0;
    }
    if(flag==0)
    {
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(mail, addressBook->contacts[i].email) == 0)//checking the duplicates.
        {
            printf("Error: Email already exists.\n");
            return 0;
        }
    }
}
    return 1;
}
void search_contact(struct AddressBook *addressBook)
{
    int choice, i;
    char search[50];
    addressBook->ir_size = 0;
    printf("\nSearch Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice\n");
        return;
    }
    while(1)
    {
        addressBook->ir_size = 0;
        printf("Enter search value: ");
        scanf(" %[^\n]", search);
        if(choice == 2)
        {
            if(validate_mobile(search, addressBook, 1) != 1)
            {
                printf("Invalid phone number\n");
                continue;
            }
        }
        if(choice == 3)
        {
            if(validate_mail(search, addressBook, 1) != 1)
            {
                printf("Invalid email\n");
                continue;
            }
        }
        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(choice == 1)
            {
                if(strcmp(addressBook->contacts[i].name, search) == 0)
                {
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;
                }
            }
            else if(choice == 2)
            {
                if(strcmp(addressBook->contacts[i].phone, search) == 0)
                {
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;
                    break;
                }
            }
            else if(choice == 3)
            {
                if(strcmp(addressBook->contacts[i].email, search) == 0)
                {
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;
                    break;
                }
            }
        }
        if(addressBook->ir_size > 0)
        {
            searchContact(addressBook, choice);
            return;
        }
        printf("Contact not found\n");
        printf("Please enter search value again.\n");
    }
}
void searchContact(struct AddressBook *addressBook, int choice)
{
    int i, index;
    printf("\n____________________________________________________________________\n");
    printf("%-8s %-20s %-15s %-30s\n",
           "S.NO", "NAME", "CONTACT", "EMAIL");
    printf("____________________________________________________________________\n");
    for(i = 0; i < addressBook->ir_size; i++)
    {
        index = addressBook->index_record[i];
        printf("%-8d %-20s %-15s %-30s\n",
               i + 1,
               addressBook->contacts[index].name,
               addressBook->contacts[index].phone,
               addressBook->contacts[index].email);
    }
    printf("____________________________________________________________________\n");
}
void edit_contact(struct AddressBook *addressBook) 
{ 
    int choice; printf("1. Edit Name\n"); 
    printf("2. Edit Phone\n"); 
    printf("3. Edit Email\n"); 
    printf("Enter your choice: "); 
    scanf("%d", &choice); 
    editContact(addressBook, choice);
}
void editContact(struct AddressBook *addressBook, int choice)
{
    char search[50];
    char mobile[15];
    char mail[50];
    int i, count = 0;
    int option;
    int index;
    printf("Enter name: ");
    scanf(" %[^\n]", search);
    printf("\n---------------------------------------------------------------\n");
    printf("%-10s%-20s%-20s%-20s\n",
           "S.NO", "NAME", "CONTACT", "EMAIL");
    printf("---------------------------------------------------------------\n");
    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].name, search) == 0)
        {
            printf("%-10d%-20s%-20s%-20s\n",
                   count + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            addressBook->index_record[count] = i;
            count++;
        }
    }
    printf("---------------------------------------------------------------\n");
    if(count == 0)
    {
        printf("Contact not found\n");
        return;
    }
    if(count > 1)
    {
        printf("Enter serial number: ");
        scanf("%d", &option);
        if(option < 1 || option > count)
        {
            printf("Invalid serial number\n");
            return;
        }
        index = addressBook->index_record[option - 1];
    }
    else
    {
        index = addressBook->index_record[0];
    }
    printf("\n1. Edit Name\n");
    printf("2. Edit Phone\n");
    printf("3. Edit Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    if(choice == 1)
    {
        printf("Enter new name: ");
        scanf(" %[^\n]", addressBook->contacts[index].name);
    }
    else if(choice == 2)
    {
        while(1)
        {
            printf("Enter new phone: ");
            scanf(" %[^\n]", mobile);
            if(strcmp(mobile, addressBook->contacts[index].phone) == 0)
            {
                printf("This is the existing phone number.\n");
                return;
            }
            if(validate_mobile(mobile, addressBook, 0))
            {
                strcpy(addressBook->contacts[index].phone, mobile);
                break;
            }
        }
    }
    else if(choice == 3)
    {
        while(1)
        {
            printf("Enter new email: ");
            scanf(" %[^\n]", mail);
            if(strcmp(mail, addressBook->contacts[index].email) == 0)
            {
                printf("This is the existing email.\n");
                return;
            }
            if(validate_mail(mail, addressBook, 0))
            {
                strcpy(addressBook->contacts[index].email, mail);
                break;
            }
        }
    }
    else
    {
        printf("Invalid choice\n");
        return;
    }
    printf("Contact updated successfully\n");
}
void contacts_list(struct AddressBook *addressBook)
{
    if((addressBook->contactCount)==0)
    {
        printf("contact list is empty");
    }
    else{
    printf("____________________________________________________________________\n");
    printf("%-10s%-20s%-20s%-20s\n","S.NO","NAME","CONTACT","EMAIL");
    printf("____________________________________________________________________\n");
    for(int i=0;i<(addressBook->contactCount);i++)
    printf("%-10d%-20s%-20s%-20s\n",i+1,addressBook->contacts[i].name,
        addressBook->contacts[i].phone,addressBook->contacts[i].email);
    printf("____________________________________________________________________\n");
    }
}
void delete_contact(struct AddressBook *addressBook)
{
    int choice;
    int i, j;
    int count = 0;
    int option;
    int index;
    char search[50];
    printf("\nDelete Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice\n");
        return;
    }
    printf("Enter search value: ");
    scanf(" %[^\n]", search);
    printf("\n---------------------------------------------------------------\n");
    printf("%-10s%-20s%-20s%-20s\n",
           "S.NO", "NAME", "CONTACT", "EMAIL");
    printf("---------------------------------------------------------------\n");
    addressBook->ir_size = 0;
    for(i = 0; i < addressBook->contactCount; i++)
    {
        if((choice == 1 &&
            strcmp(addressBook->contacts[i].name, search) == 0) ||
           (choice == 2 &&
            strcmp(addressBook->contacts[i].phone, search) == 0) ||
           (choice == 3 &&
            strcmp(addressBook->contacts[i].email, search) == 0))
        {
            printf("%-10d%-20s%-20s%-20s\n",
                   count + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            addressBook->index_record[count] = i;
            count++;
            addressBook->ir_size++;
        }
    }
    printf("---------------------------------------------------------------\n");
    if(count == 0)
    {
        printf("Contact not found\n");
        return;
    }
    /* Multiple contacts */
    if(count > 1)
    {
        printf("Enter serial number to delete: ");
        scanf("%d", &option);
        if(option < 1 || option > count)
        {
            printf("Invalid serial number\n");
            return;
        }
        index = addressBook->index_record[option - 1];
    }
    /* Only one contact */
    else
    {
        index = addressBook->index_record[0];
    }
    /* Delete selected contact */
    for(j = index; j < addressBook->contactCount - 1; j++)
    {
        addressBook->contacts[j] =
            addressBook->contacts[j + 1];
    }
    addressBook->contactCount--;
    printf("Contact deleted successfully\n");
}
void save_files(struct AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("database.csv", "wb");
    if(fp == NULL)
    {
        printf("File opening failed\n");
        return;
    }
    for(int i=0;i<addressBook->contactCount;i++)
    fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);

    fclose(fp);
}
void load_files(struct AddressBook *addressBook)
{
    FILE *fp;
    fp = fopen("database.csv", "r");
    if(fp == NULL)
    {
        addressBook->contactCount = 0;
        return;
    }
    while(fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email)!=EOF)
    {
        (addressBook->contactCount)++;
    }
    fclose(fp);
}