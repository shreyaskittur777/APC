#include "apc.h"

void print(Dlist *head)
{
    Dlist *temp = head;

    while(temp != NULL)
    {
        printf("%d", temp->data);
        temp=temp->next;
    }
    printf("\n");
}