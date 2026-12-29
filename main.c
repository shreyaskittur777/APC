#include <stdio.h>
#include <stdlib.h>
#include "apc.h"

int main(int argc, char *argv[])
{
    int i = 0, num;

    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *Rhead = NULL, *Rtail = NULL;
    Dlist *result_head = NULL, *result_tail = NULL;

    if (argc != 4)
    {
        printf("\n");
        printf("-----------------------------------------------------\n");
        printf("        APC - Arbitrary Precision Calculator         \n");
        printf("                      ~ SHREYAS ~                    \n");
        printf("-----------------------------------------------------\n");
        printf("  ERROR: Invalid number of arguments!\n");
        printf("  Usage: ./apc <number1> <operator> <number2>\n");
        printf("  Operators: +  -  *  /\n");
        printf("  Example: ./apc 123 + 456\n");
        printf("-----------------------------------------------------\n");
        printf("\n");
        return FAILURE;
    }

    // Store first number
    while (argv[1][i] != '\0')
    {
        num = argv[1][i] - '0';
        dl_insert_last(&head1, &tail1, num);
        i++;
    }

    i = 0;

    // Store second number
    while (argv[3][i] != '\0')
    {
        num = argv[3][i] - '0';
        dl_insert_last(&head2, &tail2, num);
        i++;
    }
    printf("\n");
    printf("-----------------------------------------------------\n");
    printf("        APC - Arbitrary Precision Calculator         \n");
    printf("                      ~ SHREYAS ~                    \n");
    printf("-----------------------------------------------------\n");
    printf("  Fisrt number     : ");
    print(head1);

    printf("  Second number    : ");
    print(head2);

    switch (argv[2][0])
    {
        case '+':
            printf("  << Addition Selected >>\n");
            addition(tail1, tail2, &Rhead, &Rtail);
            printf("  Result           : ");    
            print(Rhead);
            break;

        case '-':
            printf("  << subtraction Selected >>\n");         
            printf("  Result           : ");
            subtraction(tail1, tail2, &result_head, &result_tail);
            print(result_head);
            break;

        case 'x':
            printf("  << Multiplication Selected >>\n");
            multiplication(tail1, tail2);
            break;

        case '/':
            printf("  << Division Selected >>\n");
            division(tail1, tail2);
            break;

        default:
            printf("Invalid operator\n");
            return FAILURE;
    }
    printf("-----------------------------------------------------\n");
    printf("\n");
    return SUCCESS;
    
}