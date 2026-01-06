#include<stdio.h>
#include "file.h"
#include<stdlib.h>
#include<string.h>


/* Subtracts two digit-lists (assumes minuend >= subtrahend), performs borrow-aware column subtraction, and stores result into headR/tailR */
Status sub(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int res;
    int borrow = 0;

    // Process digits from LSB to MSB, subtracting corresponding digits and handling borrow
    while(temp1 != NULL || temp2 != NULL)
    {
        if(temp1 != NULL && temp2 != NULL)    // both operands have digits
        {
            res = (temp1->data - temp2->data) - borrow;
            borrow = 0;
            temp1 = temp1->prev;
            temp2 = temp2->prev;
        }
        else                                   // only minuend has digits left
        {
            res = temp1->data - borrow;
            borrow = 0;
            temp1 = temp1->prev;
        }

        if(res < 0)                            // if negative, borrow from next column
        {
            borrow = 1;
            res = 10 + res;
        }

        insert_at_first(&headR, &tailR, res); // store result digit at the front
    }

    // Remove any leading zeros from the result (but keep single zero if result is 0)
    while(headR->data == 0 && headR->next != NULL)
    {
        delete_leading_zero(&headR,&tailR);
    }

    return SUCCESS;
}
