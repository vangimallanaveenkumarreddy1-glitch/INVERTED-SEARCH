#include "main.h"

// Function definition for Display database

int display_database(hash_t arr[], int size)
{
    int count=0;
    printf("\n============================ DATABASE ==============================\n");
    printf("\n---------------------------------------------------------------------------------\n");
    printf("|%-5s|%-40s|%-4s|%-20s|%-4s|\n","Index","         Word","Count","  File Name","Count");
    printf("---------------------------------------------------------------------------------\n");
    for(int i=0;i<size;i++)
    {
        if(arr[i].main_node_link != NULL)
        {
            main_t*temp=arr[i].main_node_link;
            while(temp != NULL)
            {
                printf("| %-4d|%-40s| %-4d|",i,temp->word,temp->file_count);
                if(temp->sub_link != NULL)
                {
                    sub_t*s_t=temp->sub_link;
                    while(s_t != NULL)
                    {
                        printf(" %-20s| %-4d|",s_t->file_name,s_t->word_count);
                            if(s_t->sub_link != NULL)
                        printf("\n|%-4s |%-40s| %-4s|"," "," "," ");
                        s_t=s_t->sub_link;
                    }
                    printf("\n---------------------------------------------------------------------------------\n");
                
                }
                temp=temp->main_link;
            }
        }
        else
            count++;

    }
    if(count == size)
        return DATA_NOT_FOUND;
    else
        return SUCCESS;
}

// function Definition for create main node 

int create_main_node(char* word,char* file_name,hash_t* arr,int index)
{
    main_t* new=(main_t*)malloc(sizeof(main_t));
    if(new == NULL)
        return FAILURE;

    sub_t* sub=malloc(sizeof(sub_t));
    if(sub == NULL){
        free(new);
        return FAILURE;
    }

    strcpy(new->word,word);
    new->file_count=1;
    new->sub_link=sub;
    new->main_link=NULL;

    sub->word_count=1;
    strcpy(sub->file_name,file_name);
    sub->sub_link=NULL;

    if(arr[index].main_node_link == NULL)
    {
        arr[index].main_node_link=new;
        arr[index].index=index;
        return SUCCESS;
    }
    else
    {
        main_t*m_t,*m_p;
        sub_t*s_t,*s_p;
        m_t=arr[index].main_node_link;
        while(m_t !=NULL)
        {
            if(strcmp(word,m_t->word)== 0)
            {
                s_t=m_t->sub_link;
                while(s_t != NULL)
                {
                    s_p=s_t;
                    if(strcmp(file_name,s_t->file_name)==0)
                    {
                        s_t->word_count++;
                        free(sub);
                        free(new);
                        return SUCCESS;
                    }
                    else
                        s_t = s_t->sub_link;
                }
                s_p->sub_link=sub;
                m_t->file_count++;
                free(new);
                return SUCCESS;
            }
            m_p=m_t;
            m_t = m_t->main_link;
        }
        m_p->main_link=new;
        return SUCCESS;
    }
    return FAILURE;
}

// Function Definition for searching words in database
int search_database(char *word,hash_t arr[],int size)
{
    int index=0;
    if((word[0] >= 'A' && word[0] <= 'Z') || (word[0] >= 'a' && word[0] <= 'z'))
        index=islower(word[0]) ? word[0]-'a' : word[0]-'A';
    else
        index=26;
    main_t*temp=arr[index].main_node_link;
    printf("\n---------------------------------------------------------------------------\n");
    printf("|%-40s|%-4s|%-20s|%-4s|\n","         Word","Count","    File Name","Count");
    printf("---------------------------------------------------------------------------\n");
    while(temp != NULL)
    {
        if(strcmp(word,temp->word)==0)
        {
            printf("|%-40s| %-4d|",temp->word,temp->file_count);
            if(temp->sub_link != NULL)
            {
                sub_t*s_t=temp->sub_link;
                while(s_t != NULL)
                {
                    printf(" %-20s| %-4d|",s_t->file_name,s_t->word_count);
                    if(s_t->sub_link != NULL)
                        printf("\n|%-40s| %-4s|"," "," ");
                    s_t=s_t->sub_link;
                }
                printf("\n---------------------------------------------------------------------------\n");
            }
            return SUCCESS;
        }
        else
        temp=temp->main_link;
    }
    return FAILURE;
}

// Function definition for save database
int save_database(hash_t arr[],int size,char* file_name)
{
    FILE*fp=fopen(file_name,"w");
    if(fp == NULL)
        return FAILURE;
    for(int i=0;i<size;i++)
    {
        if(arr[i].main_node_link != NULL)
        {
            main_t*temp=arr[i].main_node_link;
            while(temp != NULL)
            {
                fprintf(fp,"#|%d|%s|%d|",i,temp->word,temp->file_count);
                if(temp->sub_link != NULL)
                {
                    sub_t*s_t=temp->sub_link;
                    while(s_t != NULL)
                    {
                        fprintf(fp,"%s|%d|",s_t->file_name,s_t->word_count);
                        s_t=s_t->sub_link;
                    }
                    fprintf(fp,"#\n");
                
                }
                temp=temp->main_link;
            }
        }
    }
    fclose(fp);
    return SUCCESS;
}

// Function definition for Update database
int update_database(hash_t arr[],int size,char* file_name)
{
    FILE*fp=fopen(file_name,"r");
    if(fp == NULL)
        return FAILURE;
    for(int i=0;i<size;i++)
    {
        if(arr[i].main_node_link != NULL)
            return FAILURE;
    }
    char token[50],word[30],file[30],buffer[1000];
    int index,file_count,word_count;
    while(fscanf(fp, "%s", buffer) != EOF)
    {
        unsigned int len = strlen(buffer);

        if (len < 2 || buffer[0] != '#' || buffer[len - 1] != '#')
            continue;

        buffer[len - 1] = '\0';
        char *tok = strtok(buffer, "|");         
        if (tok == NULL) 
            continue;

        tok = strtok(NULL, "|");               
        if (tok == NULL) 
            continue;
        int index = atoi(tok);

        tok = strtok(NULL, "|");               
        if (tok == NULL) 
            continue;
        char word[30];
        strncpy(word, tok, sizeof(word) - 1);
        word[sizeof(word) - 1] = '\0';

        tok = strtok(NULL, "|");               
        if (tok == NULL) 
            continue;
        int file_count = atoi(tok);

        main_t*temp=arr[index].main_node_link;

        main_t*new=malloc(sizeof(main_t));
        if (new == NULL) 
        { 
            fclose(fp); 
            return FAILURE; 
        }

        strncpy(new->word, word, sizeof(new->word) - 1);
        new->word[sizeof(new->word) - 1] = '\0';
        new->file_count = file_count;
        new->main_link  = NULL;
        new->sub_link   = NULL;

        for (int i = 0; i < file_count; i++)
        {
            char *fname = strtok(NULL, "|");
            char *wcnt  = strtok(NULL, "|");
            if (fname == NULL || wcnt == NULL)
                break;

            sub_t *sub = calloc(1, sizeof(sub_t));
            if (sub == NULL) break;

            strncpy(sub->file_name, fname, sizeof(sub->file_name) - 1);
            sub->file_name[sizeof(sub->file_name) - 1] = '\0';
            sub->word_count = atoi(wcnt);
            sub->sub_link   = new->sub_link;
            new->sub_link   = sub;
        }
        if(temp==NULL)
        {
            arr[index].main_node_link=new;
        }
        else{
            while(temp->main_link !=NULL)
            {
                temp=temp->main_link;
            }
            temp->main_link=new;
        }
    }
    fclose(fp);
    return SUCCESS;
}  