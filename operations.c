#include "apc.h"

int addition(Dlist *tail1, Dlist *tail2, Dlist **Rhead, Dlist **Rtail)
{
    int res, carry = 0;
    //Dlist *Rhead = NULL, *Rtail = NULL;
    Dlist *temp1 = tail1, *temp2 = tail2;

    while (temp1 != NULL || temp2 != NULL)
    {
        res = carry;
        if (temp1 != NULL && temp2 != NULL)
        {
            res = temp1->data + temp2->data + carry;
        }
        else if (temp1 != NULL && temp2 == NULL)
        {
            res = temp1->data + carry;
        }
        else if (temp1 == NULL && temp2 != NULL)
        {
            res = temp2->data + carry;
        }
        if (res > 9)
        {
            carry = res / 10;
            res = res % 10;
        }
        else
        {
            carry = 0;
        }
        dl_insert_first(Rhead, Rtail, res);
        if (temp1 != NULL)
            temp1 = temp1->prev;
        if (temp2 != NULL)
            temp2 = temp2->prev;
    }
    if (carry != 0)
    {
        dl_insert_first(Rhead, Rtail, carry);
    }
    //printf("  Result           : ");
    //print(*Rhead);

    return SUCCESS;
}

//subtraction operation
int subtraction(Dlist *tail1, Dlist *tail2, Dlist **result_head, Dlist **result_tail)
{
    int res, borrow = 0, sign = 0;
    int len1 = 0, len2 = 0;

    Dlist *temp1, *temp2, *head1, *head2, *temp;

    *result_head = NULL;
    *result_tail = NULL;

    head1 = tail1;
    head2 = tail2;

    while (head1->prev != NULL)
        head1 = head1->prev;

    while (head2->prev != NULL)
        head2 = head2->prev;

    temp = head1;
    while (temp != NULL)
    {
        len1++;
        temp = temp->next;
    }

    temp = head2;
    while (temp != NULL)
    {
        len2++;
        temp = temp->next;
    }

    /* Compare the numbers */
    if (len1 < len2)
        sign = 1;
    else if (len1 == len2)
    {
        temp1 = head1;
        temp2 = head2;

        while (temp1 != NULL)
        {
            if (temp1->data < temp2->data)
            {
                sign = 1;
                break;
            }

            if (temp1->data > temp2->data)
                break;

            temp1 = temp1->next;
            temp2 = temp2->next;
        }
    }

    /* Select the larger number for subtraction */
    if (sign == 1)
    {
        temp1 = tail2;
        temp2 = tail1;
    }
    else
    {
        temp1 = tail1;
        temp2 = tail2;
    }

    /* Perform subtraction from right to left */
    while (temp1 != NULL || temp2 != NULL)
    {
        res = 0;

        if (temp1 != NULL)
            res = temp1->data - borrow;
        else
            res = -borrow;

        if (temp2 != NULL)
            res -= temp2->data;

        if (res < 0)
        {
            res += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        dl_insert_first(result_head, result_tail, res);

        if (temp1 != NULL)
            temp1 = temp1->prev;

        if (temp2 != NULL)
            temp2 = temp2->prev;
    }

    /* Remove leading zeros */
    while (*result_head != NULL &&
           (*result_head)->data == 0 &&
           (*result_head)->next != NULL)
    {
        temp = *result_head;
        *result_head = (*result_head)->next;
        (*result_head)->prev = NULL;
        free(temp);
    }

    /* Print negative sign */
    if (sign == 1)
    printf("-");

    return SUCCESS;
}
int multiplication(Dlist *tail1, Dlist *tail2)
{
    Dlist *R1head = NULL, *R1tail = NULL;
    Dlist *R2head = NULL, *R2tail = NULL;
    Dlist *Rhead = NULL, *Rtail = NULL;

    Dlist *temp1=tail1, *temp2 = tail2;
    int res, carry, count = 0;

    while (temp2 != NULL)
    {
        temp1 = tail1;
        carry = 0;
        R1head = NULL;
        R1tail = NULL;

        while (temp1 != NULL)
        {
            res = temp1->data * temp2->data + carry;
            carry = res / 10;
            res = res % 10;

            dl_insert_first(&R1head, &R1tail, res);
            temp1 = temp1->prev;
        }

        if (carry != 0)
        {
            dl_insert_first(&R1head, &R1tail, carry);
        }
        for (int i = 0; i < count; i++)
        {
            dl_insert_last(&R1head, &R1tail, 0);
        }

        if (R2head == NULL)
        {
            R2head = R1head;
            R2tail = R1tail;
        }
        else
        {
            Rhead = NULL;
            Rtail = NULL;
            addition(R2tail, R1tail, &Rhead, &Rtail);
                R2head = Rhead;
            R2tail = Rtail;
        }
        temp2 = temp2->prev;
        count++;
    }

    printf("  Result           : ");
    print(R2head);

    return SUCCESS;
}

//division operation
int division(Dlist *tail1, Dlist *tail2)
{
    Dlist *head1 = tail1, *head2 = tail2;
    Dlist *remainder_head = NULL, *remainder_tail = NULL;
    Dlist *quotient_head = NULL, *quotient_tail = NULL;
    Dlist *new_head, *new_tail, *temp, *temp1, *temp2, *del;
    int count, len1, len2, compare, res, borrow;

    while (head1->prev != NULL){
        head1 = head1->prev;
    }
    while (head2->prev != NULL){
        head2 = head2->prev;
    }
    temp = head2;
    while (temp != NULL && temp->data == 0){
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("Division by zero not possible\n");
        return FAILURE;
    }
    temp = head1;
    while (temp != NULL)
    {
        dl_insert_last(&remainder_head, &remainder_tail, temp->data);
        count = 0;

        while (remainder_head->data == 0 && remainder_head->next != NULL)
        {
            del = remainder_head;
            remainder_head = remainder_head->next;
            remainder_head->prev = NULL;
            free(del);
        }

        while (1)
        {
            len1 = 0;
            len2 = 0;
            temp1 = remainder_head;
            while (temp1 != NULL)
            {
                len1++;
                temp1 = temp1->next;
            }
            temp2 = head2;
            while (temp2 != NULL)
            {
                len2++;
                temp2 = temp2->next;
            }
            if (len1 < len2)
                break;

            if (len1 == len2)
            {
                compare = 0;
                temp1 = remainder_head;
                temp2 = head2;

                while (temp1 != NULL && temp2 != NULL)
                {
                    if (temp1->data > temp2->data)
                    {
                        compare = 1;
                        break;
                    }
                    else if (temp1->data < temp2->data)
                    {
                        compare = -1;
                        break;
                    }
                    temp1 = temp1->next;
                    temp2 = temp2->next;
                }
                if (compare == -1)
                    break;
            }

            new_head = NULL;
            new_tail = NULL;
            borrow = 0;
            temp1 = remainder_tail;
            temp2 = tail2;

            while (temp1 != NULL || temp2 != NULL)
            {
                res = 0;
                if (temp1 != NULL)
                    res = temp1->data;
                res = res - borrow;
                if (temp2 != NULL)
                    res = res - temp2->data;

                if (res < 0)
                {
                    res = res + 10;
                    borrow = 1;
                }
                else
                {
                    borrow = 0;
                }

                dl_insert_first(&new_head, &new_tail, res);
                if (temp1 != NULL)
                    temp1 = temp1->prev;
                if (temp2 != NULL)
                    temp2 = temp2->prev;
            }
            while (remainder_head != NULL)
            {
                del = remainder_head;
                remainder_head = remainder_head->next;
                free(del);
            }
            remainder_head = new_head;
            remainder_tail = new_tail;
            while (remainder_head->data == 0 &&
                   remainder_head->next != NULL)
            {
                del = remainder_head;
                remainder_head = remainder_head->next;
                remainder_head->prev = NULL;
                free(del);
            }
            remainder_tail = remainder_head;
            while (remainder_tail->next != NULL)
                remainder_tail = remainder_tail->next;
            count++;
        }

        dl_insert_last(&quotient_head, &quotient_tail, count);
        temp = temp->next;
    }

    while (quotient_head->data == 0 &&
           quotient_head->next != NULL)
    {
        del = quotient_head;
        quotient_head = quotient_head->next;
        quotient_head->prev = NULL;
        free(del);
    }

    printf("  Result           : ");
    print(quotient_head);
    printf("\n");

    return SUCCESS;
}
