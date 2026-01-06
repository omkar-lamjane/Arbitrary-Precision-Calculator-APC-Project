#include<stdio.h>
#include "file.h"
#include<stdlib.h>
#include<string.h>



/* Adds two digit-lists from right to left, handling carry, and stores result into headR/tailR */
Status add(Dlist** head1, Dlist** tail1, Dlist** head2, Dlist** tail2)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    int carry = 0;

    // Process digits from LSB to MSB
    while(temp1 != NULL || temp2 != NULL)
    {
        int res;

        if(temp1 != NULL && temp2 != NULL)         // both operands still have digits
        {
            res = temp1->data + temp2->data + carry;
            carry = 0;
            temp1 = temp1->prev;
            temp2 = temp2->prev;
        }
        else if(temp1 != NULL && temp2 == NULL)    // only operand1 has digits left
        {
            res = temp1->data + carry;
            carry = 0;
            temp1 = temp1->prev;
        }
        else                                       // only operand2 has digits left
        {
            res = temp2->data + carry;
            carry = 0;
            temp2 = temp2->prev;
        }

        if(res > 9)                                // handle carry for two-digit result
        {
            carry = 1;
            res = res % 10;
        }

        insert_at_first(&headR, &tailR, res);      // store result digit at the front
    }

    if(carry)                                      // final carry after loop
        insert_at_first(&headR, &tailR, 1);

    return SUCCESS;
}
