#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "apc.h"
#include "types.h"

//int flag = 0; // for multiplication & division
extern int first,second,third;
Status read_and_validate(char* argv[])
{
    if(argv[1]==NULL)
    {
        printf("operand 1 not passed\n");
        return e_failure;
    }
    char *temp=argv[1];
    if(!((temp[0]>='0' && temp[0]<='9') || temp[0]=='+' || temp[0]=='-' ))
    {
        return e_failure;
    }
    int i = 0;
    if(temp[0] == '+' || temp[0] == '-')
    {
        if(temp[1] == '\0')
        {
            printf("operand should have atleast 1 character\n");
            return e_failure;
        }
        i = 1;
    }
    for(;temp[i]!=0;i++)
    {
        if(temp[i] < '0' || temp[i]>'9')
        {
            return e_failure;
        }
    }
    
    
    if(argv[2]==NULL)
    {
        printf("operator not passed\n");
        return e_failure;
    }
    temp=argv[2];
    if(temp[1]!=0)
    {
        printf("operator should have only 1 character\n");
        return e_failure;
    }
    
    if(!(temp[0]=='+' || temp[0]=='-' || temp[0]=='*' || temp[0]=='/'))
    {
        printf("operator is invalid\n");
        return e_failure;
    }
    
    if(argv[3]==NULL)
    {
        printf("operand 2 not passed\n");
        return e_failure;
    }
    temp=argv[3];
    if(!((temp[0]>='0' && temp[0]<='9') || temp[0]=='+' || temp[0]=='-'))
    return e_failure;
    i = 0;
    if(temp[0] == '+' || temp[0] == '-')
    {
        if(temp[1] == '\0')
        {
            printf("operator should have atleast 1 character\n");
            return e_failure;
        }
        i = 1;
    }
    for(;temp[i];i++)
    {
        if(temp[i]<'0' || temp[i]>'9')
        return e_failure;
    }
    return e_success;
}
int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        new->prev = (*tail);
        (*tail) = new;
    }
    return e_success;
}
int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    
    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        new->next = *head;
        *head = new;
    }
    return e_success;
}
Status convert_string_to_list(char *operand,Dlist **head,Dlist **tail)
{
    int i = 0;
    if(operand[0] == '+' || operand[0] == '-')
    i = 1;

    for(;operand[i] != '\0';i++)
    {
        int digit = operand[i] - '0';
        dl_insert_last(head, tail, digit);
    }
    return e_success;

}
int compare_numbers(char *str1, char *str2)
{
    first = second = third = 0;

    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if(len1 > len2)
    {
        third = 1;     // str1 > str2
    }
    else if(len1 < len2)
    {
        first = 1;     // str1 < str2
    }
    else
    {
        for(int i = 0; str1[i] != '\0'; i++)
        {
            if(str1[i] > str2[i])
            {
                third = 1;
                return third;
            }
            else if(str1[i] < str2[i])
            {
                first = 1;
                return first;
            }
        }
        second = 1;   // equal
        
    }
    return 0;
}
int compare_list(Dlist *head1, Dlist *head2)
{
    while(head1->data == 0 && head1->next != NULL)
    {
        head1 = head1->next;
    }
    while(head2->data == 0 && head2->next != NULL)
    {
        head2 = head2->next;
    }
    
    first = second = third = 0;

    int len1 = 0, len2 = 0;

    Dlist *temp = head1;
    
    while(temp)
    {
        len1++;
        temp = temp->next;
    }

    temp = head2;
    while(temp)
    {
        len2++;
        temp = temp->next;
    }

    if(len1 > len2)
    {
        third = 1;   // head1 > head2
        return third;
    }
    else if(len1 < len2)
    {
        first = 1;   // head1 < head2
        return first;
    }

    // Same length ----> compare digit by digit
    while(head1 && head2)
    {
        if(head1->data > head2->data)
        {
            third = 1;
            return third;
        }
        else if(head1->data < head2->data)
        {
            first = 1;
            return first;
        }

        head1 = head1->next;
        head2 = head2->next;
    }

    second = 1;  // equal
    return second;
}
void add_operation(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,Dlist **result_head,Dlist **result_tail)
{
    Dlist *temp_tail1 = *tail1;
    Dlist *temp_tail2 = *tail2;

    int carry = 0;
    int res;
    int rem;

    while((temp_tail1 != NULL && temp_tail2 != NULL))
    {

        res = temp_tail1->data + temp_tail2->data + carry;

        if(res > 9)
        {
            rem = res % 10;
            dl_insert_first(result_head,result_tail,rem);
            carry = res / 10;
        }
        else
        {
            dl_insert_first(result_head,result_tail,res);
            carry = 0;
        }

        temp_tail1 = temp_tail1->prev;
        temp_tail2 = temp_tail2->prev;
    }
    while(temp_tail1 != NULL)
    {
        res = temp_tail1->data + carry;
        dl_insert_first(result_head, result_tail, res % 10);
        carry = res / 10;
        temp_tail1 = temp_tail1->prev;
    }

    while(temp_tail2 != NULL)
    {
        res = temp_tail2->data + carry;
        dl_insert_first(result_head, result_tail, res % 10);
        carry = res / 10;
        temp_tail2 = temp_tail2->prev;
    }
    if(carry > 0)
    {
        dl_insert_first(result_head, result_tail, carry);
    }
    // if(flag == 0)
    // {
    //     print_list(*result_head);
    // }
}
void sub_operation(Dlist **larger_head, Dlist **smaller_head,Dlist **larger_tail, Dlist **smaller_tail,Dlist **result_head, Dlist **result_tail) 
{
    Dlist *temp_tail1 = *larger_tail;
    Dlist *temp_tail2 = *smaller_tail;

    int borrow = 0;
    int res;

    int val1;
    int val2;

    while (temp_tail1 != NULL && temp_tail2 != NULL)
    {
        val1 = temp_tail1->data - borrow;
        val2 = temp_tail2->data;

        if (val1 < val2)
        {
            val1 = val1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        res = val1 - val2;

        dl_insert_first(result_head, result_tail, res);

        temp_tail1 = temp_tail1->prev;
        temp_tail2 = temp_tail2->prev;
    }

    while (temp_tail1 != NULL)
    {
        val1 = temp_tail1->data - borrow;

        if (val1 < 0)
        {
            val1 = val1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        dl_insert_first(result_head, result_tail, val1);

        temp_tail1 = temp_tail1->prev;
    }
    
}
void mul_operation(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,Dlist **result_head,Dlist **result_tail)
{
    //flag = 1;
    Dlist *op2_tail = *tail2;
    int count = 0;

    while(op2_tail != NULL)
    {
        Dlist *op1_tail = *tail1;
        Dlist *temp_head = NULL;
        Dlist *temp_tail = NULL;

        int carry = 0;
        int res, rem;

        for(int i = 0; i < count; i++)
        {
            dl_insert_last(&temp_head, &temp_tail, 0);
        }

        while(op1_tail != NULL)
        {
            res = (op2_tail->data * op1_tail->data) + carry;
            rem = res % 10;
            carry = res / 10;

            dl_insert_first(&temp_head, &temp_tail, rem);

            op1_tail = op1_tail->prev;
        }

        if(carry > 0)
        {
            dl_insert_first(&temp_head, &temp_tail, carry);
        }

        if(*result_head == NULL)
        {
            *result_head = temp_head;
            *result_tail = temp_tail;
        }
        else
        {
            Dlist *old_head = *result_head;
            Dlist *old_tail = *result_tail;

            *result_head = NULL;
            *result_tail = NULL;

            add_operation(&old_head, &temp_head,&old_tail, &temp_tail,result_head, result_tail);
        }

        count++;
        op2_tail = op2_tail->prev;
    }

    // flag = 0;
    // print_list(*result_head);
}
void div_operation(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,Dlist **result_head,Dlist **result_tail)
{
    //flag = 1;  

    // if((*head2)->data == 0 && (*head2)->next == NULL)
    // {
    //     printf("Floating point Exception Error");
    //     return;
    // }

    compare_list(*head1, *head2);

    if(first == 1)
    {
        dl_insert_last(result_head, result_tail, 0);
        // flag = 0;
        // print_list(*result_head);
        return;
    }

    if(second == 1)
    {
        dl_insert_last(result_head, result_tail, 1);
        // flag = 0;
        // print_list(*result_head);
        return;
    }

    // temp1 = 0
    Dlist *temp1_head = NULL;
    Dlist *temp1_tail = NULL;
    dl_insert_first(&temp1_head, &temp1_tail, 0);

    // temp2 = 1
    Dlist *temp2_head = NULL;
    Dlist *temp2_tail = NULL;
    dl_insert_first(&temp2_head, &temp2_tail, 1);

    Dlist *temp_div_head = *head1;
    Dlist *temp_div_tail = *tail1;

    while(1)
    {
        compare_list(temp_div_head, *head2);

        if(first == 1)
            break;

        Dlist *res_head = NULL;
        Dlist *res_tail = NULL;

        sub_operation(&temp_div_head, head2,&temp_div_tail, tail2,&res_head, &res_tail);

        temp_div_head = res_head;
        temp_div_tail = res_tail;

        Dlist *temp3_head = NULL;
        Dlist *temp3_tail = NULL;

        add_operation(&temp1_head, &temp2_head,&temp1_tail, &temp2_tail,&temp3_head, &temp3_tail);

        temp1_head = temp3_head;
        temp1_tail = temp3_tail;
    }

    *result_head = temp1_head;
    *result_tail = temp1_tail;

    // flag = 0;   
    // print_list(*result_head);
}
    
void print_list(Dlist *head)
{
	/* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
        return;
	}

	else
	{
	    //printf("Head -> ");
        Dlist *temp = head;
	    while (temp)		
	    {
		    printf("%d", (temp) -> data);

		    // if (temp->next)
		    //     printf("-> ");
            
            temp = temp->next;
	    }
    	//printf(" Tail\n");
        printf("\n");
    }
}