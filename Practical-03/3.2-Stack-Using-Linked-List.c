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
    struct node *top = NULL, *newnode;
    int x;

    clrscr();

    printf("Enter data:");
    scanf("%d", &x);

    newnode = malloc(sizeof(struct node));
    newnode->data = x;
    newnode->next = top;
    top = newnode;

    printf("Element pushed.");

    getch();
}