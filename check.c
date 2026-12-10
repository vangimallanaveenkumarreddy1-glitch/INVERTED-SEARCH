#include "main.h"

// Function definition for validating arguments came by CLA
int validate_argv(int argc,char* argv[],Dlist** head,Dlist** tail)
{
    for(int i=1;argv[i] != NULL;i++)
    {
        char file[256];
        int flag=0;
        strcpy(file,argv[i]);
        for(int j=1;j<i;j++)
        {
            if(strcmp(argv[j],file) == 0)
            {
                printf("\n%s - Duplicate File is Found..\n",file);
                printf("So file is skipped..\n");
                flag=1;
                break;
            }   
        }
        
        if(strstr(file,".txt") == NULL)
        {
            printf("\n%s - Invalid File is Found..\n",file);
            printf("\nSo file is skipped..\n");
            flag=1;
        }
        FILE*fp=fopen(file,"r");
        if(fp == NULL)
        {
            printf("\n%s - File is Not Found..\n",file);
            printf("\nSo file is skipped..\n");
            flag=1;
            
        }
        else if (flag == 0 && fseek(fp, 0, SEEK_END) == 0 && ftell(fp) == 0)
        {
            printf("\n%s - File is Empty..\n",file);
            printf("\nSo file is skipped..\n");
            flag=1;
        }
        if (fp != NULL)
        fclose(fp);
        if(flag == 1)
            continue;
        else
        {
            if(insert_file(file,head,tail)==FAILURE )
                return FAILURE;
        }
    }
    if(*head== NULL)
        return FAILURE;
    return SUCCESS;
}

// Function definition for creating hashtable
void create_hash_table(hash_t arr[],int size)
{
    for(int i=0;i<size;i++)
    {
        arr[i].index=i;
        arr[i].main_node_link=NULL;
    }
}
// Function definition for insert file names into Dlist (Insert at last)
int insert_file(char* file,Dlist** head,Dlist** tail)
{
    Dlist* new=(Dlist*)malloc(sizeof(Dlist));
    if(new == NULL)
    {
        printf("\nMemory Allocation is Failed..\n");
        return FAILURE;
    }
    strcpy(new->file_name,file);
    new->prev=NULL;
    new->next=NULL;

    if(*head == NULL)
    {
        *head=new;
        *tail=new;
    }
    else
    {
        (*tail)->next=new;
        new->prev=*tail;
        *tail=new;
    }
    return SUCCESS;
}

// Function definition for creating Database
int create_data_base(Dlist* head,Dlist* tail,hash_t arr[],int size)
{
    Dlist* temp=head;
    while(temp != NULL)
    {
        FILE*fp=fopen(temp->file_name,"r");
        char word[30];
        while(fscanf(fp,"%s",word) != EOF)
        {
            int index=0;
            if((word[0] >= 'A' && word[0] <= 'Z') || (word[0] >= 'a' && word[0] <= 'z'))
                index=islower(word[0]) ? word[0]-'a' : word[0]-'A';
            else
                index=26;
            if(create_main_node(word,temp->file_name,arr,index) == FAILURE)
            {
                printf("Faild to create data base for file %s\n",temp->file_name);
                continue;
            }
        }
        fclose(fp);
        temp=temp->next;
    }
    return SUCCESS;
}

// Function definition for Validating files came from menu option
int valid_file(char *file_name)
{
     
    if (strstr(file_name, ".txt") == NULL)
        return FAILURE;
 
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL)
        return FILE_NOT_FOUND;
 
    int res = SUCCESS;
    if (fseek(fp, 0, SEEK_END) == 0 && ftell(fp) != 0)
        res = DATA_FOUND;

    fclose(fp);
    return res;
}