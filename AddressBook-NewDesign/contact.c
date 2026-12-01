#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    // Sorting contacts based on the chosen criteria

    // Bubble sorting in alphabetic order
    int c=addressBook->contactCount-1;
    for(int i=0;i<c;i++)
    {
        for(int j=0;j < c-i ;j++)
        {
            if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)//Compares two names without considering uppercase/lowercase
            {
                Contact temp = addressBook->contacts[j];//Swaps two contacts during bubble sort.
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }
    printf("\n==============================================================\n");
    printf("                     CONTACT LIST\n");
    printf("==============================================================\n");
     if(addressBook->contactCount == 0)//Checks whether the contact list is empty.
    {
        printf("              No contacts available.\n");
        printf("==============================================================\n");
        return;
    }

    printf("%-5s %-20s %-15s %-30s\n","No.", "Name", "Phone", "Email");

    printf("--------------------------------------------------------------\n");

    for(int i=0; i<addressBook->contactCount;i++)
    {
       
    printf("%-5d %-20s %-15s %-30s\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    printf("==============================================================\n");

}

    

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;//Initially sets the number of contacts to 0. 
    
 //   populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char *str)//validate name function
{
    if(!((str[0]>='A'&&str[0]<='Z')||(str[0]>='a'&&str[0]<='z')))
    {
    printf("Name must contain atleast 1 alphabet\n");
    return 0;//invalid
    }
    for(int i=0;str[i]!=0;i++)//Allows only alphabets, spaces and . in the name.
    {
        if( !((str[i]>='A'&&str[i]<='Z')||(str[i]>='a'&&str[i]<='z')||str[i]==' '||str[i]=='.')) // not valid
        {
            return 0; // invalid
        }
    }

    return 1; //valid
}
int validate_phonenumber(char *str ,AddressBook *ab)//validate phonenumber
{
    int i;
    if(strlen(str)==10)//Checks that the phone number contains exactly 10 characters.
{
    for(i=0;str[i]!=0;i++)//Checks that every character is a digit.
    {
        if( !(str[i]>='0'&&str[i]<='9')) // not valid
        {
            return 0; // invalid
        }
    }
     for(i=0;i<ab->contactCount;i++)
    {
       if(strcmp(ab->contacts[i].phone,str)==0)//Checks whether the phone number already exists.
          {
            printf("Phone number already exists.");
            return 0;
        }
    }
    return 1;//valid
}

else 
return 0;//invalid
}

int validate_email(char *str,AddressBook *ab)//validate email function
{
    int at=0,dot=0,i,atpos,dotpos;
    if(!(str[0]>='a'&&str[0]<='z'))//First character must be a lowercase alphabet.
    {
        return 0;//invalid
    }
     for(i=1;str[i] != 0;i++)
    {
        if (str[i] == '@')//Counts @.
        {
            at++;
          if (at!=1)
          {
                return 0;//invalid
          }
             atpos = i;

        }

        if (str[i] == '.')//Counts dots.
        {
            dot++;
            if (dot!=1)
            {
                return 0;//invalid
            }

            dotpos = i;
        }
        
     }
     if(at != 1 || dot != 1)//Exactly one '@' and one '.' are required.
     {
     return 0;//invalid
     }
    for(i=0;str[i]!=0;i++)
   {
        if (strcmp(str+dotpos,".com")!=0)//Checks that the email ends with .com
        {
           
            return 0;
        }
        if(str[dotpos+4]!=0)//After dot postion 4th position should be null character.
        {
            return 0;
        }

        if(atpos>dotpos)//Ensures '@' comes before '.'.
        {
            return 0;
        }
        if(dotpos-atpos<=1)//Ensures there is at least one character between @ and ..
        {
            return 0;
        }
      if( !(str[i]>='0'&&str[i]<='9'||str[i]=='@'||str[i]>='a'&&str[i]<='z'||str[i]=='.')) // not valid
        {
            return 0; // invalid
        }
    }
        for(i = 0; i < ab->contactCount; i++)
{
    if(strcmp(ab->contacts[i].email, str) == 0)//Checks whether the email already exists.
    {
         printf("The Email you entered is already exist.\n");
        return 0;//invalid
    }
}
 
return 1; //valid
}
//



void createContact(AddressBook *addressBook)
{
	// logic to create a Contacts

    char str1[30], str2[20], str3[30];
   int res;
    do
    {
        printf("Enter the name :");
        scanf(" %[^\n]", str1);
        res = validate_name(str1);
        if(res==0)
        {
        printf("Invalid input\n");
        }
    }while(res == 0); // 0 means invalid

    do
    {
        printf("Enter the phone number :");
        scanf(" %s", str2);

        res = validate_phonenumber(str2,addressBook);
         if(res==0)
        {
        printf("Invalid input\n");
        }
    }while(res == 0); // 0 means invalid
    
    do
    {
        printf("Enter the Email :");
        scanf(" %s", str3);

        res = validate_email(str3,addressBook);
         if(res==0)
        {
        printf("Invalid input\n");
        }
    }while(res == 0); // 0 means invalid






    int ind = addressBook->contactCount;
    strcpy(addressBook->contacts[ind].name, str1);//Copies the validated details into the new contact.
    strcpy(addressBook->contacts[ind].phone, str2);
    strcpy(addressBook->contacts[ind].email, str3);

    addressBook->contactCount++;//Increases the number of contacts by 1.

}
int search_by_phone(AddressBook *ab)//function to search contacts by phonenumber
{
   char str1[20];
    printf("Enter the phonenumber of the contact you want to search: ");
    scanf(" %s",str1);
    int i;
    for(i=0;i<ab->contactCount;i++)
    {
       if(strcmp(ab->contacts[i].phone,str1)==0)//Searches for an exact phone number.
          {
            return i;//Returns the index of the contact found.
        }
    }
    
    return -1;//Means contact not found.


}
int search_by_email(AddressBook *ab)//function to search contacts by email
{
   char str1[30];
    printf("Enter the Email to search: ");
    scanf(" %s",str1);
    int i;
    for(i=0;i<ab->contactCount;i++)
    {
       if(strcmp(ab->contacts[i].email,str1)==0)//Searches for an exact email.
          {
            return i;//Returns the index of the contact found.
        }
    }
    
    return -1;//Means contact not found,array index starting from 0 so -1 is return.


}
int search_by_name(AddressBook *ab)//function to search contacts by name
{
    char str1[30];
    int count=0,i,s;
    printf("Enter the Name to search: ");
   scanf(" %[^\n]", str1);
    for(i=0;i<ab->contactCount;i++)
    {
        
       if(strncasecmp(ab->contacts[i].name,str1,strlen(str1))==0)//Searches names without case sensitivity and allows a matching prefix.
       {
         s=i;
        count++;
       }
      
}
if(count==1)
{
    return s;//Return index value,contact found.
}
if(count==0)
{
    return -1;//Not contact found
}

   //To check multiple contacts of same name 
if(count>1)
{
    printf("\n==============================================================\n");
    printf("                 MULTIPLE CONTACTS FOUND\n");
    printf("==============================================================\n");

    printf("%-5s %-20s %-15s %-30s\n","No.", "Name", "Phone", "Email");

    printf("--------------------------------------------------------------\n");

    int num = 1;

    for(i = 0; i < ab->contactCount; i++)
    {
        if(strncasecmp(ab->contacts[i].name, str1, strlen(str1)) == 0)
        {
            printf("%-5d %-20s %-15s %-30s\n",num++,ab->contacts[i].name,ab->contacts[i].phone,ab->contacts[i].email);
        }
    }

    printf("==============================================================\n");

   
    return search_by_phone(ab);//if multiple contacts present call search_by_phone 
}


}


    



void searchContact(AddressBook *addressBook) 
{
    //logic for search 

    int choice;

  while(1)
{
    printf("\n==================================================\n");
    printf("                    SEARCH CONTACT\n");
    printf("==================================================\n");
    printf("1.Search by name\n2.Search by phonenumber\n3.Search by email\n4.Back to Main Menu\n");
    printf("--------------------------------------------------\n");
    printf("Enter your choice: ");
    while(scanf("%d", &choice)!=1)
        {
            printf("Invalid choice.Enter again: ");
            while(getchar()!='\n');
        }
    int res;

    switch(choice)
    {
        case 1:
             res=search_by_name(addressBook);
            if(res==-1)
            {
                printf("The Name you entered is not found!\n");
            }
            else
            {
            printf("\n--------------------------------------------------\n");
            printf("                 CONTACT FOUND\n");
            printf("--------------------------------------------------\n");    
            printf("Name : %s\n",addressBook->contacts[res].name);
            printf("Phonenumber : %s\n",addressBook->contacts[res].phone);
            printf("Email : %s\n",addressBook->contacts[res].email);
             printf("--------------------------------------------------\n");    
            }
            break;
            
        case 2:
          
            res=search_by_phone(addressBook);
            if(res==-1)
            {
                printf("The phonenumber you entered is not found!\n");
            }
            else
            {
            printf("\n--------------------------------------------------\n");
            printf("                 CONTACT FOUND\n");
            printf("--------------------------------------------------\n");   
            printf("Name : %s\n",addressBook->contacts[res].name);
            printf("Phonenumber : %s\n",addressBook->contacts[res].phone);
            printf("Email : %s\n",addressBook->contacts[res].email);
             printf("--------------------------------------------------\n");    
            }
            break;
            
        case 3:
            
             res=search_by_email(addressBook);
            if(res==-1)
            {
                printf("The Email you entered is not found!\n");
            }
            else
            {
            printf("\n--------------------------------------------------\n");
            printf("                 CONTACT FOUND\n");
             printf("--------------------------------------------------\n");    
            printf("Name : %s\n",addressBook->contacts[res].name);
            printf("Phonenumber : %s\n",addressBook->contacts[res].phone);
            printf("Email : %s\n",addressBook->contacts[res].email);
             printf("--------------------------------------------------\n");    
            }
            break;
        case 4:
          return;
          default:
          printf("Invalid input");
        }

    }

}

void editContact(AddressBook *addressBook)
//logic for edit contact
{
 do
{
    int choice,field,index=-1;
printf("\n==================================================\n");
printf("                  EDIT CONTACT\n");
printf("==================================================\n");

printf("1. Edit Name\n2. Edit Phone\n3. Edit Email\n4. Back\n");

printf("--------------------------------------------------\n");
printf("Enter your choice: ");//enter the choice 
while(scanf("%d", &choice)!=1)
        {
            printf("Invalid choice.Enter again: ");
            while(getchar()!='\n');
        }
switch(choice)
{
    case 1:  
           index=search_by_name(addressBook);//Gets the contact's array index.
           if(index==-1)
            {
                printf("Contact not found\n");
                break;

            }
            else
            {
            printf("\n--------------------------------------------------\n");
            printf("                 CONTACT FOUND\n");
            printf("--------------------------------------------------\n");      
            printf("Name : %s\n",addressBook->contacts[index].name);
            printf("Phonenumber : %s\n",addressBook->contacts[index].phone);
            printf("Email : %s\n",addressBook->contacts[index].email);
            printf("--------------------------------------------------\n");  
            }
           break;
    case 2:
           index=search_by_phone(addressBook);//Gets the contact's array index.
           if(index==-1)
            {
                printf("Contact not found\n");
                break;
            }
            else
            {
            printf("\n--------------------------------------------------\n");
            printf("                 CONTACT FOUND\n");
            printf("--------------------------------------------------\n");     
            printf("Name : %s\n",addressBook->contacts[index].name);
            printf("Phonenumber : %s\n",addressBook->contacts[index].phone);
            printf("Email : %s\n",addressBook->contacts[index].email);
            printf("--------------------------------------------------\n");  
            }
            break;
           
    case 3:
           index=search_by_email(addressBook);//Gets the contact's array index.
            if(index==-1)
            {
                printf("Contact not found\n");
                break;
            }
            else
            {
            printf("\n--------------------------------------------------\n");
            printf("                 CONTACT FOUND\n");
            printf("--------------------------------------------------\n");     
            printf("Name : %s\n",addressBook->contacts[index].name);
            printf("Phonenumber : %s\n",addressBook->contacts[index].phone);
            printf("Email : %s\n",addressBook->contacts[index].email);
            printf("--------------------------------------------------\n");  
            }
            break;
        case 4:
        return;    
           
           default:
           printf("Invalid choice\n");
 }
 if(index != -1)
 {
 do
 {   
printf("\nEnter the field to edit:\n");
printf("--------------------------------------------------\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");
printf("--------------------------------------------------\n");
    printf("Enter your choice: ");
   while(scanf("%d", &field)!=1)
        {
            printf("Invalid choice.Enter again: ");
            while(getchar()!='\n');
        }
char newValue[30];
int res;
    switch(field)
    {
        case 1:
         do
        {   printf("Enter new name: ");//Enter the new name to update
            scanf(" %[^\n]", newValue);

            res = validate_name(newValue);
        }while(res == 0);
        strcpy(addressBook->contacts[index].name, newValue);//Replaces the old name with the new name.
        printf("--------------------------------------------------\n");  
        printf("Name updated successfully!\n");
        printf("--------------------------------------------------\n");  
        printf("Name : %s\n",addressBook->contacts[index].name);
        printf("Phonenumber : %s\n",addressBook->contacts[index].phone);
        printf("Email : %s\n",addressBook->contacts[index].email);
        printf("--------------------------------------------------\n");  
            
        break;


        case 2:
        do
       {
            printf("Enter new phonenumber: ");//Enter the new phonenumber to update
             scanf(" %[^\n]", newValue);
             res = validate_phonenumber(newValue,addressBook);
             if(res==0)
             {
                printf("Invalid phonenumber!");
             }
       }while(res == 0);// 0 means invalid
        strcpy(addressBook->contacts[index].phone, newValue);//Replaces the old phonenumber with the new phonenumber.
        printf("--------------------------------------------------\n");  
        printf("Phonenumber updated successfully!\n");
        printf("--------------------------------------------------\n");  
        printf("Name : %s\n",addressBook->contacts[index].name);
        printf("Phonenumber : %s\n",addressBook->contacts[index].phone);
        printf("Email : %s\n",addressBook->contacts[index].email);
        printf("--------------------------------------------------\n");  
        break;

        case 3:
         do
       {
            printf("Enter new email: ");//Enter the new email to update
            scanf(" %[^\n]", newValue);
             res = validate_email(newValue,addressBook);
       }while(res == 0);// 0 means invalid
       strcpy(addressBook->contacts[index].email, newValue);////Replaces the old email with the new email.
       printf("--------------------------------------------------\n");  
       printf("Email updated successfully!\n");
       printf("--------------------------------------------------\n");  
       printf("Name : %s\n",addressBook->contacts[index].name);
        printf("Phonenumber : %s\n",addressBook->contacts[index].phone);
        printf("Email : %s\n",addressBook->contacts[index].email);
        printf("--------------------------------------------------\n");  
        break;
        case 4:
        break;

        default:
            printf("Invalid field choice\n");
    }
 }while(field!=4);
}
}while(1);
}



	
    


void deleteContact(AddressBook *addressBook)
{
    //logic to delete contact
do{	
    int choice;
    int index;

    printf("\n==================================================\n");
    printf("                 DELETE CONTACT\n");
    printf("==================================================\n");

    printf("1. Delete by Name\n2. Delete by Phone\n3. Delete by Email\n4. Back\n");

    printf("--------------------------------------------------\n");
    printf("Enter your choice: ");
   while(scanf("%d", &choice)!=1)
        {
            printf("Invalid choice.Enter again: ");
            while(getchar()!='\n');
        }
    switch(choice)
    {
        case 1:
            index = search_by_name(addressBook);
            break;

        case 2:
            index = search_by_phone(addressBook);
            break;

        case 3:
            index = search_by_email(addressBook);
            break;
            case 4:
            return;

        default:
            printf("Invalid choice\n");
    }

    if(index == -1)
    {
        printf("Contact not found\n");
        continue;
    }

    for(int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;//Decreases the total contact count by 1.
    printf("--------------------------------------------------\n");
    printf("Contact deleted successfully!\n");
    printf("--------------------------------------------------\n");
}while(1);
}
   

