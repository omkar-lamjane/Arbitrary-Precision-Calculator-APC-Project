#ifndef FILE_H
#define FILE_H

typedef enum 
{
    SUCCESS,
    FAILURE
}Status;

typedef enum
{
    ad,
    sb,
    ml,
    dv,
    mod
}operation;

typedef struct node
{
    int data;
    struct node* prev;
    struct node* next;
}Dlist;

extern Dlist *head1, *tail1;
extern Dlist *head2, *tail2;
extern Dlist *headR, *tailR;
extern Dlist *headR1, *tailR1;
extern Dlist *headR2, *tailR2;
extern Dlist *qouH ,*qouT ;
extern Dlist *currentH ,*currentT;

Status add(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2);
Status sub(Dlist** head1,Dlist** tail1,Dlist** head2,Dlist** tail2);
Status mul(Dlist** head1, Dlist** tail1, Dlist** head2,Dlist** tail2);
Status divi(Dlist** head1, Dlist** tail1, Dlist** head2,Dlist** tail2);

Status read_and_valid(char **argv, int* flag);
Status check_oprand_lenth(char *,char *);
operation checkOperation(char *argv);
Status first_operand(char *op1,Dlist** head1,Dlist** tail1);
Status second_operand(char *op2,Dlist** head2,Dlist** tail2);
Status insert_at_last(Dlist** head ,Dlist **tail, int num);
Status insert_at_first(Dlist** head ,Dlist **tail, int res);
Status delete_list(Dlist **head, Dlist **tail);
Status compare_list(Dlist* head1,Dlist* head2);
Status delete_leading_zero(Dlist **head,Dlist **tail);


#endif