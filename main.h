#ifndef MAIN_H
#define MAIN_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

// Linked list to maintain the list of input filenames
typedef struct node
{
    char f_name[20];
    struct node *link;
}Slist;

// Subnode stores file-specific word count and filename
typedef struct sub
{
    int word_count;
    char f_name[30];
    struct sub *link;
}sub_node;

// Main node stores each unique word and its file details
typedef struct main
{
    char word[30];
    int file_count;
    sub_node *subnode_link;
    struct main *link;
}main_node;

// Hash table containing 27 indices, each pointing to a main node list
typedef struct hash
{
    int index;
    struct main *link;
}hash_t;

// Status values for function results
typedef enum 
{
    SUCCESS,
    FAILURE
}Status;

// Function declarations
void create_database(Slist *head,hash_t *arr);
void display_database(hash_t *arr);
void search_database(hash_t *arr,char *word);
void update_database(Slist **head, char *f_name, hash_t *arr);
void save_database(hash_t *arr,char *f_name);

#endif