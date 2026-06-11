#ifndef APC_H
#define APC_H

#include "types.h" 

typedef struct node
{
	int data;
	struct node *prev;
	struct node *next;
}Dlist;


/* Read and validate Encode args from argv */
Status read_and_validate(char *argv[]);
int dl_insert_last(Dlist **head, Dlist **tail, int data);
Status convert_string_to_list(char *operand,Dlist **head,Dlist **tail);
int compare_numbers(char *str1, char *str2);
int compare_list(Dlist *head1, Dlist *head2);
void add_operation(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,Dlist **result_head,Dlist **result_tail);
void sub_operation(Dlist **larger_head, Dlist **smaller_head,Dlist **larger_tail, Dlist **smaller_tail,Dlist **result_head, Dlist **result_tail);
void mul_operation(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,Dlist **result_head,Dlist **result_tail);
void div_operation(Dlist **head1,Dlist **head2,Dlist **tail1,Dlist **tail2,Dlist **result_head,Dlist **result_tail);
void print_list(Dlist *head);

#endif