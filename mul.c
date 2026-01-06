#include<stdio.h>
#include "file.h"
#include<stdlib.h>
#include<string.h>


/* Performs long multiplication using digit-linked-lists: computes partial products for each digit of operand2,
   shifts them appropriately, sums them into headR1, and removes leading zeros from the final product */
Status mul(Dlist** head1, Dlist** tail1, Dlist** head2,Dlist** tail2)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    int count=0, carry = 0;

    /* iterate over each digit of multiplier (from LSB to MSB) */
    while(temp2 != NULL )
    {
        int res, countfor = 1;
        count++;
        temp1 = *tail1;

        /* multiply current digit of multiplier with all digits of multiplicand */
        while(temp1 != NULL)
        {
            res = (temp1->data * temp2->data) + carry;
            carry = 0;

            if(res > 9)                                // compute carry and digit when product exceeds one digit
            {
                carry = res / 10;
                res = res % 10;
            }

            if(count == 1)                             // first partial product (no positional shift)
            {
                insert_at_first(&headR1 ,&tailR1,res);
            }
            else
            {
                if(countfor == 1)                      // insert zeros once to apply positional shift for this partial product
                {
                    for(int i=1; i<count; i++)
                    {
                        insert_at_first(&headR2 ,&tailR2,0);
                    }
                    countfor++;
                }
                insert_at_first(&headR2 ,&tailR2,res);  // store digit of shifted partial product
            }

            temp1 = temp1->prev;
        }

        if(carry)
        {
            if(count == 1)                             // append final carry for first partial product
            {
                insert_at_first(&headR1 ,&tailR1,carry);
                carry = 0;
            }
            else                                      // append final carry for shifted partial product
            {
                insert_at_first(&headR2 ,&tailR2,carry);
                carry = 0;
            }
        }

        temp2 = temp2->prev;

        if(count > 1)
        {
            add(&headR1,&tailR1,&headR2,&tailR2);     // add the new shifted partial product into running total

            if(count > 1)
            {
                /* free old partial lists and move the sum (headR) into headR1 for next iteration */
                delete_list(&headR1 , &tailR1);
                delete_list(&headR2, &tailR2);
                headR2 = NULL;
                tailR2 = NULL;
                headR1 = headR;
                tailR1 = tailR;
                headR = NULL;
                tailR = NULL;
            }
        }
    }

    /* remove leading zeros from final product */
    while(headR1->data == 0 && headR1->next != NULL)
    {
        delete_leading_zero(&headR1,&tailR1);
    }
    return SUCCESS;
}
