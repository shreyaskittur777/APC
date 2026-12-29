#ifndef APC_H
#define APC_H

#include<stdio.h>
#include<stdlib.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    int data;
    struct node *next;
    struct node *prev;
}Dlist;



//functions

//insert numbers at last 
int dl_insert_last(Dlist **head, Dlist **tail, int data);

// insert numbers at fisrt
int dl_insert_first(Dlist **head, Dlist **tail, int data);

//printing list 
void print(Dlist *head);

//addition operation
int addition(Dlist *tail1, Dlist *tail2, Dlist **Rhead, Dlist **Rtail);

//subtracton operation 
int subtraction(Dlist *tail1, Dlist *tail2, Dlist **result_head, Dlist **result_tail);

//multiplication operation
int multiplication(Dlist *tail1, Dlist *tail2);

//division operation
int division(Dlist *tail1, Dlist *tail2);

#endif