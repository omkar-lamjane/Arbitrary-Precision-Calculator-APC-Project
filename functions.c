#include<stdio.h>
#include "file.h"
#include<stdlib.h>
#include<string.h>

/* Remove a single leading zero node from a digit list (or free the list if single node) */
Status delete_leading_zero(Dlist **head,Dlist **tail)
{
    if(*head == NULL)               // empty list -> nothing to remove
    {
        return FAILURE;
    }
    else if(*head == *tail)         // single-node list -> free it and reset head/tail
    {
        free(*head);
        *head = NULL;
        *tail = NULL;
        return SUCCESS;
    }
    else                            // more than one node -> remove first node and update head
    {
        *head = (*head)->next;
        free((*head)->prev);
        (*head)->prev = NULL;
        return SUCCESS;
    }
}

/* Free all nodes in a list and reset head/tail pointers */
Status delete_list(Dlist **head, Dlist **tail)
{
    if(*tail == NULL)                   // empty list -> nothing to free
    {
        return FAILURE;
    }
    if(*head == *tail)                  // single-node list -> free it and reset head/tail
    {
        free(*tail);
        *head = NULL;
        *tail = NULL;
        return SUCCESS;
    }
    while((*tail)->prev != NULL)        // free nodes from tail backwards until only head remains
    {
        *tail = (*tail)->prev;
        free((*tail)->next);
    }
    free(*head);                        // free the head node
    *head = NULL;
    *tail = NULL;
    return SUCCESS;
}

/* Insert a digit node at the front of the list (MSB side) */
Status insert_at_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)             // memory allocation failure
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if(*head == NULL)           // empty list -> new node becomes head and tail
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    else                        // non-empty list -> link new node before current head
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
        return SUCCESS;
    }
}

/* Insert a digit node at the end of the list (LSB side) */
Status insert_at_last(Dlist** head ,Dlist **tail, int num)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new==NULL)               // memory allocation failure
    {
        printf("Memory not allocated\n");
        return FAILURE;
    }
    else
    {
        new->data = num;
        new->prev = NULL;
        new->next = NULL;
    }

    if(*head == NULL && *tail == NULL)  // empty list -> new node becomes head and tail
    {
        *head = new;
        *tail = new;
    }
    else                                 // non-empty list -> append after tail
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }
    return SUCCESS;
}

/* Compare two operand strings by magnitude: length first, then lexicographic if equal length */
Status check_oprand_lenth(char *argv1,char *argv3)
{
    if(strlen(argv1) > strlen(argv3))           // first operand longer -> greater magnitude
        return SUCCESS;
    else if(strlen(argv1) < strlen(argv3))      // first operand shorter -> smaller magnitude
        return FAILURE;
    else if(strlen(argv1) == strlen(argv3))     // equal length -> compare lexicographically
    {
        if(strcmp(argv1,argv3) > 0)             // argv1 > argv3
            return SUCCESS;
        else if(strcmp(argv1,argv3) < 0)        // argv1 < argv3
            return FAILURE;
        else                                    // equal strings -> treat as argv1 >= argv3
            return SUCCESS;
    }
}

/* Map operator string to internal enum (ad,sb,ml,dv,mod) */
operation checkOperation(char *argv)
{
    if(strcmp(argv,"+") == 0)           // addition
        return ad;
    else if(strcmp(argv,"-") == 0)      // subtraction
        return sb;
    else if(strcmp(argv,"X") == 0 || strcmp(argv,"x") == 0) // multiplication
        return ml;
    else if(strcmp(argv,"/")==0)        // division
        return dv;
    else if(strcmp(argv,"%")==0)        // modulo
        return mod;
    else
        return FAILURE;                 // unknown operator
}

/* Compare two digit lists by magnitude: longer list wins, or lexicographically if equal length */
Status compare_list(Dlist* head1,Dlist* head2)
{
    int count1=0,count2=0;
    Dlist* temp1 = head1;
    Dlist* temp2 = head2;

    while(temp1 != NULL)                // count nodes in first list
    {
        count1++;
        temp1 = temp1->next;
    }
    while (temp2 != NULL)               // count nodes in second list
    {
        count2++;
        temp2 = temp2->next;
    }

    if(count1 > count2)                 // more digits -> larger magnitude
        return SUCCESS;
    else if (count1 < count2)           // fewer digits -> smaller magnitude
        return FAILURE;
    else
    {
        temp1 = head1;
        temp2 = head2;
        while(temp1 != NULL)            // equal length -> compare digit by digit
        {
            if(temp1->data > temp2->data)   // first differing digit decides
                return SUCCESS;
            else if(temp1->data < temp2->data)
                return FAILURE;
            else
            {
                temp1 = temp1->next;
                temp2 = temp2->next;
            }
        }
        return SUCCESS;                 // numbers are equal -> treat as SUCCESS (>=)
    }
    
}
