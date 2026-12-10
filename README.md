# Inverted Search — C Project

A menu-driven **Inverted Search** system implemented in C using a **hash table** and **linked lists**. It indexes every word from one or more `.txt` files and maps each word to the list of files where it appears, along with its frequency. This is the core data structure behind search engines.

---

## Project Details

| Field | Value |
|---|---|
| **Project** | Inverted Search |
| **Author** | VANGIMALLA NAVEEN KUMAR REDDY |
| **Maill** | vangimallanaveenkumarreddy1@gmail.com |
| **Language** | C |
| **Build** | `make` |
| **Hash Buckets** | 27 (a–z + 1 for non-alphabetic) |

---

## Description

The program takes one or more `.txt` file names as command-line arguments, validates them (extension, existence, non-empty, no duplicates), and stores the valid file names in a **doubly linked list**.

It then reads every word from each file and inserts it into a **hash table** of 27 buckets:

- Buckets `0–25` → words starting with `a–z` (case-insensitive)
- Bucket `26` → non-alphabetic words

Each bucket holds a linked list of **main nodes** (unique words). Each main node holds a linked list of **sub nodes** (files where the word occurs, with per-file word count).

The user can **create**, **display**, **search**, **save**, and **update** the database through a simple menu.

---

## Features

- Validates command-line file arguments
  - `.txt` extension check
  - File existence check
  - Empty-file check
  - Duplicate-file check
- Builds an inverted index from multiple files
- Displays the full index in a tabular format
- Searches for any word and shows all files + counts
- Saves the index to a `.txt` file in a custom format
- Restores / rebuilds the index from a saved file
- Confirmation prompts before overwrite / exit
- Handles empty database, missing files, invalid inputs

---

## Data Structures

```c
typedef struct sub_node {
    int word_count;
    char file_name[30];
    struct sub_node *sub_link;
} sub_t;

typedef struct main_node {
    char word[30];
    int file_count;
    struct sub_node *sub_link;
    struct main_node *main_link;
} main_t;

typedef struct hash_table {
    int index;
    struct main_node *main_node_link;
} hash_t;

typedef struct node {
    struct node *prev;
    char file_name[20];
    struct node *next;
} Dlist;
```

---

## File Structure

```
.
├── main.c        # main(), menu loop, dispatches user choices
├── main.h        # struct definitions, macros, prototypes
├── check.c       # validate_argv, create_hash_table, insert_file,
│                 # create_data_base, valid_file
├── fun.c         # create_main_node, display_database, search_database,
│                 # save_database, update_database
├── makefile      # build rules
└── README.md     # this file
```

---

## Build

```bash
make          # compiles main.c, check.c, fun.c → a.out
make clean    # removes object files and a.out
```

**Makefile:**

```make
CC      = gcc
CFLAGS  = -Wall -Wextra
TARGET  = a.out
OBJ     = main.o check.o fun.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

main.o: main.c main.h
	$(CC) $(CFLAGS) -c main.c

check.o: check.c main.h
	$(CC) $(CFLAGS) -c check.c

fun.o: fun.c main.h
	$(CC) $(CFLAGS) -c fun.c

clean:
	rm -f $(OBJ) $(TARGET)
```

---

## Usage

```bash
./a.out <file1.txt> <file2.txt> <file3.txt> ...
```

**Example:**

```bash
./a.out f1.txt f2.txt f3.txt
```

### Menu

```
MENU :
---------
1. CREATE DATABASE
2. DISPLAY DATABASE
3. SEARCH DATABASE
4. SAVE DATABASE
5. UPDATE DATABASE
6. EXIT
```

| Option | Action |
|---|---|
| **1** | Read every valid file and build the inverted index |
| **2** | Print the full index in a tabular format |
| **3** | Search for a word; show all files + counts |
| **4** | Save the index to a `.txt` file (custom format) |
| **5** | Rebuild the index from a saved file |
| **6** | Exit with Y/N confirmation |

---

## Sample Input Files

**f1.txt**
```
int search_database(char word,hash_t arr,int size) hello
woww woww
```

**f2.txt**
```
apple banana cherry
dog elephant fox
grape horse ice
Hello hello HELLO apple apricot avocado
woww woww
```

**f3.txt**
```
hello world hello
world hello world
woww woww
```

---

## Sample Output

### Validation

```
==============================  INVERTED INDEXIG    ==================================
Validation is Success..
```

### Display Database (partial)

```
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
```

### Search

```
Enter Word : hello

---------------------------------------------------------------------------
|            Word                        |Count|File Name           |Count|
---------------------------------------------------------------------------
|hello                                   | 3   | f1.txt             | 1   |
|                                        |     | f2.txt             | 1   |
|                                        |     | f3.txt             | 3   |
---------------------------------------------------------------------------
```

### Save

```
Enter File Name : naveen.txt
naveen.txt is Not Found File...
Do you want to Create? (y/n) : y
Database Saved to naveen.txt Successfully..
```

### Update

```
Enter File Name to Update : naveen.txt
Database Updated Successfully..
```

### Exit

```
Do You Need To Terminate The Programe (Y/N) : y
Program Terminated Successfully...
```

---

## Saved File Format

Each line in the saved `.txt` file:

```
#|index|word|file_count|file1|count1|file2|count2|...|#
```

**Example (`saved_database.txt`):**

```
#|0|arr,int|1|f1.txt|1|#
#|0|apple|1|f2.txt|2|#
#|0|apricot|1|f2.txt|1|#
#|0|avocado|1|f2.txt|1|#
#|1|banana|1|f2.txt|1|#
#|2|cherry|1|f2.txt|1|#
#|3|dog|1|f2.txt|1|#
#|4|elephant|1|f2.txt|1|#
#|5|fox|1|f2.txt|1|#
#|6|grape|1|f2.txt|1|#
#|7|hello|3|f1.txt|1|f2.txt|1|f3.txt|3|#
#|7|horse|1|f2.txt|1|#
#|7|Hello|1|f2.txt|1|#
#|7|HELLO|1|f2.txt|1|#
#|8|int|1|f1.txt|1|#
#|8|ice|1|f2.txt|1|#
#|18|search_database(char|1|f1.txt|1|#
#|18|size)|1|f1.txt|1|#
#|22|word,hash_t|1|f1.txt|1|#
#|22|woww|3|f1.txt|2|f2.txt|2|f3.txt|2|#
#|22|world|1|f3.txt|3|#
```

---

## Edge Cases Handled

| Case | Behavior |
|---|---|
| Invalid file extension | "Invalid File is Found.." — skipped |
| File does not exist | "File is Not Found.." — skipped |
| Empty file | "File is Empty.." — skipped |
| Duplicate file | "Duplicate File is Found.." — skipped |
| All files invalid | Validation fails, program exits |
| Empty database display | "No DATA Found in Data Base..." |
| Word not found in search | "<word> Not Found in Data Base..." |
| Save to nonexistent file | Asks "Do you want to Create?" |
| Save to non-empty file | Asks "Do you want to Overwrite?" |
| Update when DB not empty | Returns FAILURE (must be empty first) |
| Invalid menu choice | "Invalid chooise...." |
| Exit confirmation | Y/N prompt before terminating |

---

## Exit Codes

| Code | Meaning |
|---|---|
| `0` (SUCCESS) | Normal exit |
| `-1` (FAILURE) | Validation / operation failure |
| `-2` (DATA_NOT_FOUND) | No data in database |
| `-3` (FILE_NOT_FOUND) | File missing |
| `1` (DATA_FOUND) | Data present in file |

---

## License

This project is for educational purposes. Free to use and modify.
