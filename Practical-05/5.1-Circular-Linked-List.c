
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int info;
    struct node *next;
};

struct node *head = NULL;

struct node *mk(int x)
{
    struct node *n = malloc(sizeof(struct node));
    n->info = x;
    n->next = NULL;
    return n;
}

void insEnd(int x)
{
    struct node *n = mk(x), *t;

    if(head == NULL)
    {
        head = n;
        n->next = head;
        return;
    }

    t = head;

    while(t->next != head)
        t = t->next;

    t->next = n;
    n->next = head;
}

void insBefore(int x, int p)
{
    struct node *n = mk(x), *t, *prev;
    int i;

    if(p < 1 || head == NULL)
    {
        if(p == 1 && head == NULL)
        {
            head = n;
            n->next = head;
        }
        else
            printf("Invalid position\n");
        return;
    }

    if(p == 1)
    {
        t = head;

        while(t->next != head)
            t = t->next;

        n->next = head;
        t->next = n;
        head = n;
        return;
    }

    t = head;

    for(i = 1; i < p - 1 && t->next != head; i++)
        t = t->next;

    if(i != p - 1)
    {
        printf("Invalid position\n");
        free(n);
        return;
    }

    n->next = t->next;
    t->next = n;
}

void delFirst()
{
    struct node *t, *d;

    if(head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    d = head;

    if(head->next == head)
    {
        head = NULL;
        free(d);
        return;
    }

    t = head;

    while(t->next != head)
        t = t->next;

    head = head->next;
    t->next = head;
    free(d);

    printf("First node deleted\n");
}

void delAfter(int p)
{
    struct node *t, *d;
    int i;

    if(head == NULL || p < 1)
    {
        printf("Invalid position\n");
        return;
    }

    t = head;

    for(i = 1; i < p && t->next != head; i++)
        t = t->next;

    if(i != p)
    {
        printf("Invalid position\n");
        return;
    }

    d = t->next;

    if(d == t)
    {
        head = NULL;
        free(d);
        return;
    }

    t->next = d->next;

    if(d == head)
        head = d->next;

    free(d);

    printf("Node deleted\n");
}

void show()
{
    struct node *t;

    if(head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    t = head;

    do
    {
        printf("%d -> ", t->info);
        t = t->next;
    }
    while(t != head);

    printf("HEAD\n");
}

int main()
{
    int ch, x, p;

    for(;;)
    {
        printf("\n1.Insert at end");
        printf("\n2.Insert before position");
        printf("\n3.Delete first node");
        printf("\n4.Delete after position");
        printf("\n5.Display");
        printf("\n0.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("Enter data: ");
                scanf("%d", &x);
                insEnd(x);
                break;

            case 2:
                printf("Enter data and position: ");
                scanf("%d%d", &x, &p);
                insBefore(x, p);
                break;

            case 3:
                delFirst();
                break;

            case 4:
                printf("Enter position: ");
                scanf("%d", &p);
                delAfter(p);
                break;

            case 5:
                show();
                break;

            case 0:
                return 0;

            default:
                printf("Wrong choice\n");
        }
    }
}
