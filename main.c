/*
 * =============================================================================
 *  Project : Arbitrary Precision Calculator (APC)
 *  Title   : APC — Big Integer Arithmetic Using Doubly Linked Lists
 *  Author  : Omkar Lamjane
 *  Date    : 07-Dec-2025
 *
 *  Description:
 *    This program implements an Arbitrary Precision Calculator capable of
 *    performing arithmetic operations on integers of unlimited length.
 *    It supports signed operands and handles numbers larger than the built-in
 *    data types (int, long, long long) by storing each digit in a doubly
 *    linked list.
 *
 *    Supported Operations:
 *      - Addition       (+)
 *      - Subtraction    (-)
 *      - Multiplication (X or x)
 *      - Division       (/)
 *      - Modulo         (%)
 *
 *    Key Features:
 *      - Handles very large integers of arbitrary size.
 *      - Supports signed inputs such as +123, -456, +4 - -2, -4 + -2, etc.
 *      - Uses column-wise arithmetic (manual method) implemented via linked lists.
 *      - Generates quotient and remainder for division.
 *      - Removes unnecessary leading zeros in all operations.
 *
 *    Data Structures Used:
 *      - Dlist : Doubly linked list node containing a single digit.
 *      - head1, tail1 : List for first operand.
 *      - head2, tail2 : List for second operand.
 *      - headR, tailR : Result lists for various operations.
 *      - qouH, qouT   : Quotient list used during division.
 *      - currentH, currentT : Remainder tracking during division.
 *
 *    Internal Logic Includes:
 *      - Digit-wise addition with carry
 *      - Digit-wise subtraction with borrow
 *      - Long multiplication using partial product sums
 *      - Long division (repeated subtraction method)
 *      - Input validation, sign handling, and operator checking
 *
 *    Usage:
 *      ./apc <first_operand> <operator> <second_operand>
 *
 *    Examples:
 *      ./apc +123 + -456
 *      ./apc -999 X 888
 *      ./apc 987654321 / 12345
 *      ./apc -123 % +10
 *
 *  Notes:
 *      - Leading '+' and '-' signs are handled explicitly.
 *      - Operands may contain only digits (after removing sign).
 *      - Division by zero is safely checked and reported.
 *      - All arithmetic is performed using linked lists, not built-in types.
 * =============================================================================
 */

 

#include<stdio.h>
#include "file.h"
#include<string.h>
#include<stdlib.h>

/* Globals for operand signs: +1 for positive, -1 for negative */
int sign_op1 = +1;
int sign_op2 = +1;

/* Global digit-lists used across operations and results */
Dlist *head1 = NULL, *tail1 = NULL;
Dlist *head2 = NULL, *tail2 = NULL;
Dlist *headR = NULL, *tailR = NULL;
Dlist *headR1 = NULL, *tailR1 = NULL;
Dlist *headR2 = NULL, *tailR2 = NULL;
Dlist* qouH = NULL, *qouT = NULL ;
Dlist* currentH = NULL, *currentT = NULL;

/* Handles argument parsing, applies signed operations, and dispatches to add/sub/mul/div/mod logic */
int main(int argc,char *argv[])
{
    int print_flag = 1;

    /* Validate argument count and entry point */
    if(argc == 4)
    {
        /* Validate input strings and extract optional leading signs */
        if(read_and_valid(argv,&print_flag) == SUCCESS)
        {
            /* ---------- Addition block (handles signed operands) ---------- */
            if((checkOperation(argv[2])) == ad)
            {
                first_operand(argv[1],&head1,&tail1);
                printf("+\n");
                second_operand(argv[3],&head2,&tail2);

                /* If signs match, add magnitudes; otherwise subtract appropriately */
                if(sign_op1 == sign_op2)
                {
                    /* same sign => add magnitudes */
                    if(add(&head1,&tail1,&head2,&tail2) == SUCCESS)
                    {
                        while(headR->data == 0 && headR->next != NULL)
                            delete_leading_zero(&headR,&tailR);

                        printf("\t");
                        if(sign_op1 == -1 && !(headR->data == 0 && headR->next == NULL))
                            printf("-");

                        Dlist *temp = headR;
                        while(temp != NULL)
                        {
                            printf("%d",temp->data);
                            temp = temp->next;
                        }
                        printf("\n");
                    }
                    else { printf("Failed to perform Addition...!"); }
                }
                else
                {
                    /* signs differ -> perform subtraction: larger - smaller */
                    int flag = 0; /* 1 if op1 >= op2 in magnitude */
                    if(check_oprand_lenth(argv[1], argv[3]) == SUCCESS)
                        flag = 1;
                    else
                        flag = 0;

                    int result_sign = flag ? sign_op1 : sign_op2;

                    if(flag)
                    {
                        if(sub(&head1,&tail1,&head2,&tail2) == SUCCESS)
                        {
                            while(headR->data == 0 && headR->next != NULL)
                                delete_leading_zero(&headR,&tailR);

                            printf("\t");
                            if(result_sign == -1 && !(headR->data == 0 && headR->next == NULL))
                                printf("-");

                            Dlist *temp = headR;
                            while(temp != NULL)
                            {
                                printf("%d",temp->data);
                                temp = temp->next;
                            }
                            printf("\n");
                        }
                        else { printf("Failed to perform Addition/Subtraction...!"); }
                    }
                    else
                    {
                        if(sub(&head2,&tail2,&head1,&tail1) == SUCCESS)
                        {
                            while(headR->data == 0 && headR->next != NULL)
                                delete_leading_zero(&headR,&tailR);

                            printf("\t");
                            if(result_sign == -1 && !(headR->data == 0 && headR->next == NULL))
                                printf("-");

                            Dlist *temp = headR;
                            while(temp != NULL)
                            {
                                printf("%d",temp->data);
                                temp = temp->next;
                            }
                            printf("\n");
                        }
                        else { printf("Failed to perform Addition/Subtraction...!"); }
                    }
                }

                /* cleanup after addition */
                delete_list(&headR, &tailR);
                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);

                headR = tailR = NULL;
                head1 = tail1 = NULL;
                head2 = tail2 = NULL;

                return 0;
            }

            /* ---------- Subtraction block (treats a - b as a + (-b)) ---------- */
            else if((checkOperation(argv[2])) == sb)
            {
                first_operand(argv[1],&head1,&tail1);
                printf("-\n");
                second_operand(argv[3],&head2,&tail2);

                int original_sign2 = sign_op2;
                sign_op2 = -sign_op2; /* flip sign of second operand to reuse addition logic */

                /* same logic as addition now */
                if(sign_op1 == sign_op2)
                {
                    if(add(&head1,&tail1,&head2,&tail2) == SUCCESS)
                    {
                        while(headR->data == 0 && headR->next != NULL)
                            delete_leading_zero(&headR,&tailR);

                        printf("\t");
                        if(sign_op1 == -1 && !(headR->data == 0 && headR->next == NULL))
                            printf("-");

                        Dlist *temp = headR;
                        while(temp != NULL)
                        {
                            printf("%d",temp->data);
                            temp = temp->next;
                        }
                        printf("\n");
                    }
                    else { printf("Failed to perform Addition...!"); }
                }
                else
                {
                    int flag = 0;
                    if(check_oprand_lenth(argv[1], argv[3]) == SUCCESS) 
                    flag = 1; 
                    else 
                    flag = 0;
                    int result_sign = flag ? sign_op1 : sign_op2;

                    if(flag)
                    {
                        if(sub(&head1,&tail1,&head2,&tail2) == SUCCESS)
                        {
                            while(headR->data == 0 && headR->next != NULL)
                                delete_leading_zero(&headR,&tailR);

                            printf("\t");
                            if(result_sign == -1 && !(headR->data == 0 && headR->next == NULL))
                                printf("-");

                            Dlist *temp = headR;
                            while(temp != NULL)
                            {
                                printf("%d",temp->data);
                                temp = temp->next;
                            }
                            printf("\n");
                        }
                        else { printf("Failed to perform Subtraction...!"); }
                    }
                    else
                    {
                        if(sub(&head2,&tail2,&head1,&tail1) == SUCCESS)
                        {
                            while(headR->data == 0 && headR->next != NULL)
                                delete_leading_zero(&headR,&tailR);

                            printf("\t");
                            if(result_sign == -1 && !(headR->data == 0 && headR->next == NULL))
                                printf("-");

                            Dlist *temp = headR;
                            while(temp != NULL)
                            {
                                printf("%d",temp->data);
                                temp = temp->next;
                            }
                            printf("\n");
                        }
                        else { printf("Failed to perform Subtraction...!"); }
                    }
                }

                /* restore second operand original sign and cleanup */
                sign_op2 = original_sign2;

                delete_list(&headR, &tailR);
                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);

                headR = tailR = NULL;
                head1 = tail1 = NULL;
                head2 = tail2 = NULL;

                return 0;
            }

            /* ---------- Multiplication block (handles signed multiplication) ---------- */
            else if(checkOperation(argv[2])==ml)
            {
                first_operand(argv[1],&head1,&tail1);
                printf("X\n");
                second_operand(argv[3],&head2,&tail2);

                /* result sign = sign_op1 * sign_op2 */
                int result_sign = sign_op1 * sign_op2;

                if(mul(&head1,&tail1,&head2,&tail2) == SUCCESS)
                {
                    Dlist *temp = headR1;
                    /* skip leading zeros in headR1 if needed */
                    while(headR1 && headR1->data == 0 && headR1->next != NULL)
                        delete_leading_zero(&headR1,&tailR1);

                    printf("\t");
                    /* print minus if negative and not zero */
                    if(result_sign == -1 && !(headR1->data == 0 && headR1->next == NULL))
                        printf("-");

                    while(temp != NULL)
                    {
                        printf("%d",temp->data);
                        temp = temp->next;
                    }
                    printf("\n");
                }
                else
                {
                    printf("Failed to perform multiplication...!\n");
                }

                /* cleanup after multiplication */
                delete_list(&headR1, &tailR1);
                delete_list(&headR,&tailR);

                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);

                headR = tailR = NULL;
                headR1 = tailR1 = NULL;
                head1 = tail1 = NULL;
                head2 = tail2 = NULL;

                return 0;
            }

            /* ---------- Division block (prints quotient and remainder with signs) ---------- */
            else if(checkOperation(argv[2])==dv)
            {
                first_operand(argv[1],&head1,&tail1);
                printf("/\n");
                second_operand(argv[3],&head2,&tail2);

                /* quotient sign = sign_op1 * sign_op2; remainder sign = sign_op1 */
                int q_sign = sign_op1 * sign_op2;
                int r_sign = sign_op1;

                if(divi(&head1,&tail1,&head2,&tail2) == SUCCESS)
                {
                    /* print quotient */
                    printf("Quotient - ");
                    /* remove leading zeros from qouH if any */
                    while(qouH && qouH->data == 0 && qouH->next != NULL)
                        delete_leading_zero(&qouH,&qouT);

                    if(qouH == NULL)
                        printf("0\n");
                    else
                    {
                        if(q_sign == -1 && !(qouH->data == 0 && qouH->next == NULL)) printf("-");
                        Dlist *temp = qouH;
                        while(temp != NULL) { printf("%d", temp->data); temp = temp->next; }
                        printf("\n");
                    }

                    /* print remainder */
                    printf("Remainder - ");
                    while(currentH && currentH->data == 0 && currentH->next != NULL)
                        delete_leading_zero(&currentH,&currentT);

                    if(currentH == NULL)
                        printf("0\n");
                    else
                    {
                        if(r_sign == -1 && !(currentH->data == 0 && currentH->next == NULL)) printf("-");
                        Dlist *temp1 = currentH;
                        while(temp1 != NULL) { printf("%d", temp1->data); temp1 = temp1->next; }
                        printf("\n");
                    }
                }
                else
                {
                    printf("Failed to perform Division...!\n");
                }

                /* cleanup after division */
                delete_list(&headR, &tailR);
                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);
                delete_list(&qouH,&qouT);
                delete_list(&currentH,&currentT);

                headR = tailR = NULL;
                head1 = tail1 = NULL;
                head2 = tail2 = NULL;
                qouH = qouT = NULL;
                currentH = currentT = NULL;

                return 0;
            }

            /* ---------- Modulo block (prints signed remainder) ---------- */
            else if(checkOperation(argv[2]) == mod)
            {
                first_operand(argv[1],&head1,&tail1);
                printf("%%\n");
                second_operand(argv[3],&head2,&tail2);

                /* divisor sign does not affect magnitude; remainder sign = sign_op1 */
                int r_sign = sign_op1;

                if(divi(&head1,&tail1,&head2,&tail2) == SUCCESS)
                {
                    /* remainder is currentH */
                    while(currentH && currentH->data == 0 && currentH->next != NULL)
                        delete_leading_zero(&currentH,&currentT);

                    printf("Remainder - ");
                    if(currentH == NULL) printf("0\n");
                    else
                    {
                        if(r_sign == -1 && !(currentH->data == 0 && currentH->next == NULL)) printf("-");
                        Dlist *temp1 = currentH;
                        while(temp1 != NULL)
                        {
                            printf("%d",temp1->data);
                            temp1 = temp1->next;
                        }
                        printf("\n");
                    }
                }
                else
                {
                    printf("Failed to perform Modulo...!\n");
                }

                /* cleanup after modulo */
                delete_list(&headR, &tailR);
                delete_list(&head1, &tail1);
                delete_list(&head2, &tail2);
                delete_list(&qouH,&qouT);
                delete_list(&currentH,&currentT);

                headR = tailR = NULL;
                head1 = tail1 = NULL;
                head2 = tail2 = NULL;
                qouH = qouT = NULL;
                currentH = currentT = NULL;
            }
        
        }
        else
        {
            /* Print usage when read_and_valid sets print_flag */
            if(print_flag)
            {
                printf("\n------------------------------------------------------------------------------------\n");
                printf("\t\t👉 Usage : ./a.out <first_operand> <operator> <second_operand>\n");
                printf("------------------------------------------------------------------------------------\n\n");
            }
            return 0;
        }
    }
    else
    {
       /* Print usage when argument count is incorrect */
       if(print_flag)
            {
                printf("\n------------------------------------------------------------------------------------\n");
                printf("\t\t👉 Usage : ./a.out <first_operand> <operator> <second_operand>\n");
                printf("------------------------------------------------------------------------------------\n\n");
            }
            return 0;
    }
}

/* Converts first operand string into a digit-linked-list and prints it */
Status first_operand(char *op1,Dlist **head1,Dlist **tail1)
{
    int i=0;
    while(op1[i] != '\0')
    {
        if(insert_at_last(head1,tail1,(op1[i]-48))==SUCCESS)
        {
            i++;
        }
        else
        {
            printf("Error\n");
        }
    }

    Dlist *temp = *head1;
    printf("\t");
    while(temp != NULL)
    {
        printf("%d",temp->data);
        temp = temp->next;
    }
    printf("\n");
}

/* Converts second operand string into a digit-linked-list and prints it */
Status second_operand(char *op2,Dlist **head2,Dlist **tail2)
{
    int i=0;
    while(op2[i] != '\0')
    {
        if(insert_at_last(head2,tail2,(op2[i]-48))==SUCCESS)
        {
            i++;
        }
        else
        {
            printf("Error\n");
        }
    }

    printf("\t");
    Dlist *temp = *head2;
    while(temp != NULL)
    {
        printf("%d",temp->data);
        temp = temp->next;
    }
    printf("\n");
    printf("  ---------------------\n");
}

/* Validates operands and operator; extracts optional leading signs into sign_op1/sign_op2 and checks division-by-zero */
Status read_and_valid(char **argv,int *print_flag)
{
    int i = 0;

    /* parse sign of first operand */
    sign_op1 = +1;
    if (argv[1][0] == '+' || argv[1][0] == '-') {
        if (argv[1][0] == '-') sign_op1 = -1;
        /* remove first char */
        memmove(argv[1], argv[1] + 1, strlen(argv[1])); /* shifts terminator too */
    }

    i = 0;
    while (argv[1][i] != '\0')
    {
        if(argv[2][0] == '/')
        {
            int j = 0, flag = 1;
            while(argv[1][j] != '\0')
            {
                if(argv[1][j] != '0')
                {
                    flag = 0;
                    break;
                }
                j++;
            }
            if(flag)
            {
                printf("Quotient  = 0\nRemainder = 0\n");
                *print_flag = 0;
                return FAILURE;
            }
        }

        if(argv[1][i] < '0' || argv[1][i] > '9')
        {
            printf("\n❌ Error : Check First Operand - Enter only digits (with optional leading + or -)...!\n");
            return FAILURE;
        }
        else
            i++;
    }

    if((argv[2][0] != '+') && (argv[2][0] != '-') && (argv[2][0] != 'X' && argv[2][0] != 'x') && (argv[2][0] != '/') && (argv[2][0] != '%'))
    {
        printf("\n❌ Error : Only use '+' , '-' , 'X' or 'x' , '/' and '%%' operator\n");
        return FAILURE;
    }

    /* parse sign of second operand */
    sign_op2 = +1;
    if (argv[3][0] == '+' || argv[3][0] == '-') {
        if (argv[3][0] == '-') sign_op2 = -1;
        memmove(argv[3], argv[3] + 1, strlen(argv[3]));
    }

    i = 0;
    while(argv[3][i] != '\0')
    {
        if(argv[2][0] == '/')
        {
            int j = 0,flag = 1;
            while(argv[3][j] != '\0')
            {
                if(argv[3][j] != '0' )
                {
                    flag = 0;
                    break;
                }
                j++;
            }
            if(flag)
            {
                 printf("❌ Error : Cannot divide by ZERO (infinite result)\n");
                *print_flag = 0;
                return FAILURE;
            }
        }
        if(argv[3][i] < '0' || argv[3][i] > '9')
        {
            printf("\n❌ Error : Check Second Operand - Enter only digits (with optional leading + or -)...!\n");
            return FAILURE;
        }
        else
            i++;
    }
    return SUCCESS;
}
