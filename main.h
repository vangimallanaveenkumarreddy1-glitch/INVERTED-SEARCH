#ifndef MAIN
#define MAIN

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define DATA_NOT_FOUND -2
#define DATA_FOUND 1
#define FILE_NOT_FOUND -3

typedef struct sub_node
{
    int word_count;
    char file_name[30];
    struct sub_node*sub_link;
}sub_t;

typedef struct main_node
{
    char word[30];
    int file_count;
    struct sub_node*sub_link;
    struct main_node*main_link;
}main_t;

typedef struct hash_table
{
    int index;
    struct main_node*main_node_link;
}hash_t;

typedef struct node
{
    struct node*prev;
    char file_name[20];
    struct node*next;
}Dlist;

int validate_argv(int argc,char *argv[],Dlist** head,Dlist** tail);
int create_data_base(Dlist* head,Dlist* tail,hash_t arr[],int size);       
int insert_file(char* file_name,Dlist** head,Dlist** tail);
int create_main_node(char* word,char* file_name,hash_t* hash,int index);
void create_hash_table(hash_t arr[],int size);
int display_database(hash_t arr[], int size);
int search_database(char* word,hash_t arr[],int size);
int save_database(hash_t arr[],int size,char* file_name);
int valid_file(char* file_name);
int update_database(hash_t arr[],int size,char* file_name);
void insert_word(char* word,char* file_name,hash_t arr[],int size);
#endif