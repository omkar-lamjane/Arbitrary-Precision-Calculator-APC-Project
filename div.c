#include<stdio.h>
#include "file.h"
#include<stdlib.h>
#include<string.h>


/* Performs long division on two digit-linked-lists: builds quotient (qouH) and remainder (currentH) */
Status divi(Dlist** head1, Dlist** tail1, Dlist** head2,Dlist** tail2)
{
    Dlist* dividendH = *head1;
    Dlist* dividendT = *tail1;
    Dlist* divisorH = *head2;
    Dlist* divisorT = *tail2;

    currentH = currentT = NULL;     /* current remainder being built */
    qouH = qouT = NULL;             /* quotient list */
    headR = tailR = NULL;           /* temporary result list used by sub() */

    /* iterate digits of dividend from most significant to least */
    while(dividendH != NULL)
    {
        insert_at_last(&currentH,&currentT,dividendH->data);   /* bring down next digit into remainder */

        while(currentH->data == 0 && currentH->next != NULL)  /* remove leading zeros from current remainder */
        {
            delete_leading_zero(&currentH,&currentT);
        }

        if(compare_list(currentH, divisorH) == SUCCESS)      /* if current >= divisor then we can subtract divisor */
        {
            int q_count = 0;
            while(compare_list(currentH,divisorH) == SUCCESS) /* subtract divisor repeatedly to find quotient digit */
            {
                sub(&currentH,&currentT,&divisorH,&divisorT); /* current = current - divisor (magnitude) */
                delete_list(&currentH,&currentT);             /* free old current, replace with headR */
                currentH = headR;
                currentT = tailR;
                headR = NULL;
                tailR = NULL;
                q_count++;
            }
            insert_at_last(&qouH,&qouT,q_count);             /* append the quotient digit */
        }
        else
        {
            insert_at_last(&qouH,&qouT,0);                   /* quotient digit is zero when current < divisor */
        }
        dividendH = dividendH->next;                         /* move to next dividend digit */
    }

    while(qouH->data == 0 && qouH->next != NULL)            /* remove leading zeros from quotient */
    {
        delete_leading_zero(&qouH,&qouT);
    }

    return SUCCESS;
}
