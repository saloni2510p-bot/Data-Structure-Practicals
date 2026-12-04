#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

void main()
{
    struct node *newnode, *head = NULL;
    int x;

    clrscr();

    printf("Enter data:");
    scanf("%d", &x);

    newnode = malloc(sizeof(struct node));
    newnode->data = x;
    newnode->next = head;
    head = newnode;

    printf("Node inserted at front.");

    getch();
}