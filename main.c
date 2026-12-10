/* 
    Project  : Inverted Search  
    Author   : C Reddy Vasantha Narasimha Reddy
    Roll No. : 26015_093
    Language : C

Description :

            This project implements an Inverted Search system using a hash table and linked
    lists. It builds a searchable index from multiple text files, mapping every word to the
    list of files where it appears along with its frequency in each file. This is the core
    data structure used by search engines to quickly locate documents containing a word.

            The program takes one or more .txt file names as command-line arguments, validates
    them (extension, existence, non-empty, no duplicates), and stores the valid file names
    in a doubly linked list. It then reads every word from each file and inserts it into a
    hash table of 27 buckets (a-z plus one for non-alphabetic words). Each bucket holds a
    linked list of main nodes (unique words); each main node holds a linked list of sub nodes
    (files where the word occurs, with word_count per file). The user can create the database,
    display it, search for a word, save the index to a file, update from a saved file, and
    exit through a simple menu.

Structure of the Project:

    1. main.c   : Contains the main function, menu loop, and dispatches user choices to the
                  appropriate functions.
    2. main.h   : Contains struct definitions (sub_t, main_t, hash_t, Dlist) and function
                  prototypes.
    3. check.c  : Contains validate_argv(), create_hash_table(), insert_file(),
                  create_data_base(), and valid_file().
    4. fun.c    : Contains create_main_node(), display_database(), search_database(),
                  save_database(), and update_database().

Data Structures:

    sub_t   : stores word_count, file_name, and sub_link (next file for the same word).
    main_t  : stores word, file_count, sub_link (list of files), main_link (next word).
    hash_t  : stores index (0..26) and main_node_link (head of bucket).
    Dlist   : doubly linked list node storing a validated file_name.

Operations:

    1. CREATE DATABASE  - Read every file in the Dlist and insert all words into the hash table.
    2. DISPLAY DATABASE - Print the full inverted index in a tabular format.
    3. SEARCH DATABASE  - Search for a word and show all files containing it with counts.
    4. SAVE DATABASE    - Write the index to a .txt file in a custom format.
    5. UPDATE DATABASE  - Rebuild the index from a previously saved file.
    6. EXIT             - Terminate the program with confirmation.

Usage:
    Sample INPUT: ./a.out f1.txt f2.txt f3.txt

    Sample MENU:

        MENU :
        ---------
        1. CREATE DATABASE
        2. DISPLAY DATABASE
        3. SEARCH DATABASE
        4. SAVE DATABASE
        5. UPDATE DATABASE
        6. EXIT

        Enter your choice : 2

    Sample OUTPUT (partial):

        ============================ DATABASE ==============================

        ---------------------------------------------------------------------------------
        |Index|             Word                       |Count|File Name           |Count|
        ---------------------------------------------------------------------------------
        | 0   |apple                                   | 1   | f2.txt             | 2   |
        ---------------------------------------------------------------------------------
        | 0   |apricot                                 | 1   | f2.txt             | 1   |
        ---------------------------------------------------------------------------------
        | 0   |avocado                                 | 1   | f2.txt             | 1   |
        ---------------------------------------------------------------------------------
        | 1   |banana                                  | 1   | f2.txt             | 1   |
        ---------------------------------------------------------------------------------
        | 2   |cherry                                  | 1   | f2.txt             | 1   |
        ---------------------------------------------------------------------------------
        | 7   |hello                                   | 3   | f1.txt             | 1   |
        |     |                                        |     | f2.txt             | 1   |
        |     |                                        |     | f3.txt             | 3   |
        ---------------------------------------------------------------------------------
        | 7   |Hello                                   | 1   | f2.txt             | 1   |
        ---------------------------------------------------------------------------------
        | 7   |HELLO                                   | 1   | f2.txt             | 1   |
        ---------------------------------------------------------------------------------
        | 22  |woww                                    | 3   | f1.txt             | 2   |
        |     |                                        |     | f2.txt             | 2   |
        |     |                                        |     | f3.txt             | 2   |
        ---------------------------------------------------------------------------------
        | 22  |world                                   | 1   | f3.txt             | 3   |
        ---------------------------------------------------------------------------------

    Sample SEARCH:

        Enter Word : hello

        ---------------------------------------------------------------------------
        |            Word                        |Count|File Name           |Count|
        ---------------------------------------------------------------------------
        |hello                                   | 3   | f1.txt             | 1   |
        |                                        |     | f2.txt             | 1   |
        |                                        |     | f3.txt             | 3   |
        ---------------------------------------------------------------------------

    Sample SAVE:

        Enter File Name : naveen.txt
        naveen.txt is Not Found File...
        Do you want to Create? (y/n) : y
        Database Saved to naveen.txt Successfully..

    Sample UPDATE:

        Enter File Name to Update : naveen.txt
        Database Updated Successfully..
*/
#include "main.h"
#include<stdio.h>

int main(int argc,char *argv[])
{
    // Declearing head & tail for Dlist
    printf("\n==============================  INVERTED INDEXIG    ==================================\n");
    Dlist* head=NULL;
    Dlist* tail=NULL;
    
    // validating CLA
    if(validate_argv(argc,argv,&head,&tail) == FAILURE)
    {
        printf("\nValidation Failed..\n");
        return FAILURE;
    }
    else
        printf("\nValidation is Success..\n");
    // Creating a Hash Table
    hash_t arr[27];
    create_hash_table(arr,27);

    int op=0,exit=1;

    // Displaying menu for the user
     do{
        printf("\nMENU :\n---------\n");
        printf("1. CREATE DATABASE\n2. DISPLAY DATABASE\n3. SEARCH DATABASE\n4. SAVE DATABASE\n5. UPDATA DATABASE\n6. EXIT\n");
        printf("\n  Enter your choice : ");
        scanf("%d",&op);
        switch(op)
        {
            // Creating Data base by calling Function definition
            case 1: if(create_data_base(head,tail,arr,27) == FAILURE)
                    {
                        printf("\nDatabase Creation is Failed..\n");
                        return FAILURE;
                    }
                    else
                        printf("\nDatabase Creation is Success..\n");
                break;

            // Displaying Data base by calling Function definition
            case 2: if(display_database(arr,27)== DATA_NOT_FOUND)
                    {
                        printf("No DATA Found in Data Base...\n");
                    }
                break;
            // Search a Word in Data base by calling Function definition
            case 3: char word[20];
                    printf("Enter Word : ");
                    scanf("%s",word);
                    if(search_database(word,arr,27) == FAILURE)
                    {
                        printf("%s Not Found in Data Base...\n",word);
                    }
                break;
            // Save Data base by calling Function definitions
            case 4: char s_file[30];
                    printf("Enter File Name : ");
                    scanf("%s",s_file);
                    int s_res=valid_file(s_file);
                    if(s_res == FAILURE)
                    {
                        printf("%s is Invalid File Name...\n",s_file);
                        break;
                    }
                    else if(s_res == FILE_NOT_FOUND)
                    {
                        printf("%s is Not Found File...\nDo you want to Create? (y/n) : ",s_file);
                        char choice;
                        scanf(" %c", &choice);
                        if(choice == 'y' || choice == 'Y')
                        {
                            if(save_database(arr,27,s_file)== SUCCESS)
                                printf("\nDatabase saved into \'%s\' Successfully....\n",s_file);
                            else
                                printf("Database Not saved into %s..\n",s_file);
                        }
                        else
                        {
                            printf("File Not Saved...\n");
                            break;
                        }
                    }
                    else if(s_res == DATA_FOUND)
                    {
                        printf("%s is Not a Empty File...\nDo you want to Overwrite? (y/n) : ",s_file);
                        char choice;
                        scanf(" %c", &choice);
                        if(choice == 'y' || choice == 'Y')
                        {
                            if(save_database(arr,27,s_file) == FAILURE)
                            {
                                printf("Failed to save database to %s\n",s_file);
                                break;
                            }
                            else
                                printf("Database Saved to %s Successfully..\n",s_file);
                        }
                        else
                        {
                            printf("File Not Saved...\n");
                            break;
                        }
                    }
                    else
                    {
                        if(save_database(arr,27,s_file) == FAILURE)
                        {
                            printf("Failed to save database to %s\n",s_file);
                            return FAILURE;
                        }
                        else
                            printf("Database Saved to %s Successfully..\n",s_file);
                    }
                break;

            // Update Data base by calling Function definitions
            case 5: char u_file[30];
                    printf("Enter File Name to Update : "); 
                    scanf("%s",u_file);
                    int u_res=valid_file(u_file);   
                    if(u_res == FAILURE)
                    {
                        printf("%s is Invalid File Name...\n",u_file);
                        break;
                    }
                    else if(u_res == FILE_NOT_FOUND)
                    {
                        printf("%s is Not Found...\n",u_file);
                        break;
                    }
                    else if(u_res == DATA_FOUND)
                    {
                        if(update_database(arr,27,u_file)==SUCCESS)
                        {
                            printf("Database Updated Successfully..\n");
                        }
                        else
                        {
                            printf("Database Update is Failed..\n");
                            break;
                        }
                    }
                    else
                    {
                        printf("%s is Empty File...\n",u_file);
                        break;
                    }
                break;
            // Exiting from program by Conformation
            case 6: printf("\n Do You Need To Terminate The Programe (Y/N) : ");
                    char ans;
                    scanf(" %c",&ans);
                    exit=(ans == 'Y' || ans == 'y') ? 0 : 1;
                    if(exit==1)
                        printf("Program Termination Cancilled Successfully..\n");
                    break;
            default : printf("Invalid chooise....\n");                               
        }

    }while(exit);
    printf("Program Terminated Successfully...\n");

}