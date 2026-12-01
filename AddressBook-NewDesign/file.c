#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{  
    int i;
    FILE *fptr=fopen("contact.csv","w");//Opens the file contact.csv in write mode.
    if(fptr==NULL)//Checks whether opening the file failed.
    {
        printf("file open failed\n");
        return;
    }
    fprintf(fptr,"#%d\n",addressBook->contactCount);//Writes the number of contacts into the file.
    for(i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);//Writes name, phone and email into the csv file.
    }
    fclose(fptr);//Closes the file after reading/writing is finished.
   
    
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    int i;
    FILE *fp=fopen("contact.csv","r");//Opens the existing CSV file in read mode.
    if(fp==NULL)//Checks whether opening the file failed.
    {
        printf("file open failed\n");
        return;
    }
    fscanf(fp,"#%d\n",&addressBook->contactCount);//Reads the number of contacts stored in the first line and puts it into contactCount.
    for(i=0;i<addressBook->contactCount;i++)//Repeats the reading operation for every saved contact.
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);//Closes the file after loading is complete.

    
}
