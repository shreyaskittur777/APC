#include "apc.h"
//insert at last in dll
int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *newnode = malloc(sizeof(Dlist));
    if(newnode == NULL)
    {
        return FAILURE;
    }
    newnode->next = NULL;
    newnode->prev = NULL;
    newnode->data = data;
    
    if(*head == NULL)
    {
      *head = newnode;
      *tail = newnode;
    }
    else{
    newnode->prev=*tail;
    (*tail)->next = newnode;
    *tail =newnode;
    }
    return SUCCESS;
}

//insert at first in dll
int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
   Dlist *newnode = malloc(sizeof(Dlist));
   if(newnode == NULL)
   {
       return FAILURE;
   }
   newnode ->prev =NULL;
   newnode ->next =NULL;
   newnode ->data =data;
   if(*head == NULL)
   {
       *head = newnode;
       *tail = newnode;
       return SUCCESS;
   }
   newnode -> next =*head;
   (*head) -> prev = newnode;
   *head = newnode;
   return SUCCESS;
}