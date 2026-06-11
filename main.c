#include<stdio.h>
#include<string.h>
#include "types.h"
#include "apc.h"

int first = 0;
int second  = 0;
int third = 0;

// getting the sign
int get_sign(char *str)
{
    if(str[0] == '-')
        return -1;
    return 1;
}

//Multiplying operator with second operand sign
char mul_operator_operand(char op, int sign2)
{
    if(sign2 == -1)
    {
        if(op == '+')
            return '-';
        else if(op == '-')
            return '+';
    }
    return op;
}

int perform_operation(char *argv[],char op)
{
    char *str1 = argv[1];
    char *str2 = argv[3];

    int sign1 = get_sign(str1);
    int sign2 = get_sign(str2);

    char operator = argv[2][0];

    char operator1 = mul_operator_operand(operator, sign2);

    if(operator == '+')
    {
        if(sign1 == sign2)
        {
            return '+';
        }
        else
        {
            return '-';
        }
    }
    else if(operator == '-')
    {
        if(sign1 == sign2)
        {
            return '-';
        }
        else
        {
            return '+';
        }
    }

    return operator1;
}

int get_result_sign(char *argv[])
{
    int sign1 = get_sign(argv[1]);
    int sign2 = get_sign(argv[3]);
    char op = argv[2][0];

    int result_sign = 1;

    if(op == '+')
    {
        if(sign1 == sign2)
        {
            result_sign = sign1;
        }
        else
        {
            if(third == 1)       // num1 > num2
                result_sign = sign1;
            else if(first == 1)  // num1 < num2
                result_sign = sign2;
        }
    }
    else if(op == '-')
    {
        if(sign1 != sign2)
        {
            result_sign = sign1;
        }
        else
        {
            if(third == 1)       // num1 > num2
                result_sign = sign1;
            else if(first == 1)  // num1 < num2
                result_sign = -sign1;
        }
    }
    else if(op == '*' || op == '/')
    {
        result_sign = sign1 * sign2;
    }

    return result_sign;
}
int main(int argc,char *argv[])
{
    char *str1 = argv[1];
    char *str2 = argv[3];
    int ret;

    if(argc < 4)
    {
        printf("Invalid number of arguments\n");
        return 0;
    }

    ret = read_and_validate(argv);

    if(ret == e_failure)
    {
        printf("Invalid args\n");
        return 0;
    }

    compare_numbers(str1,str2);
    char operator = perform_operation(argv, argv[2][0]);
    //printf("%c",operator);
    int result_sign = get_result_sign(argv);
    //printf("%d",result_sign);

    // char *str1 = argv[1];
    // char *str2 = argv[3];

    // compare_numbers(str1,str2);

    Dlist *head1 = NULL;
    Dlist *head2 = NULL;
    Dlist *tail1 = NULL;
    Dlist *tail2 = NULL;

    
    Dlist *result_head = NULL;
    Dlist *result_tail = NULL;

    convert_string_to_list(argv[1],&head1,&tail1);
    convert_string_to_list(argv[3],&head2,&tail2);

    print_list(head1);
    print_list(head2);

    switch(operator)
    {
        case '+' :

            add_operation(&head1,&head2,&tail1,&tail2,&result_head,&result_tail);
            //print_list(result_head);
            break;

        case '-':

        {
            Dlist *larger_head;
            Dlist *larger_tail;
            Dlist *smaller_head;
            Dlist *smaller_tail;

            result_head = NULL;
            result_tail = NULL;

            if(third == 1)   // str1 > str2
            {
                larger_head = head1;
                larger_tail = tail1;
                smaller_head = head2;
                smaller_tail = tail2;
            }
            else if(first == 1)   // str1 < str2
            {
                larger_head = head2;
                larger_tail = tail2;
                smaller_head = head1;
                smaller_tail = tail1;
            }
            else   // equal numbers
            {
                dl_insert_last(&result_head, &result_tail, 0);
                print_list(result_head);
                break;
            }

            sub_operation(&larger_head, &smaller_head,&larger_tail, &smaller_tail,&result_head, &result_tail);
            //print_list(result_head);

            break;
        }

        case '*' :

            mul_operation(&head1,&head2,&tail1,&tail2,&result_head,&result_tail);
            //print_list(result_head);
            break;

        case '/' :
        {
            if((head2)->data == 0 && (head2)->next == NULL)
            {
                printf("Floating point Exception Error");
                return 0;
            }
           div_operation(&head1,&head2,&tail1,&tail2,&result_head,&result_tail);
           //print_list(result_head);
            break;
        }

        default :

            printf("Invalid Input\n");
    }
    while(result_head->data == 0 && result_head->next != NULL)
    {
        result_head = result_head->next;
    }

    if(result_sign == -1)
    {
        printf("-");
    }

    print_list(result_head);
    return 0; 
} 