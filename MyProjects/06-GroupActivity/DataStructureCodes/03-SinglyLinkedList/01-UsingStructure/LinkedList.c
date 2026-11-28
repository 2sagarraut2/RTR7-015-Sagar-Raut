#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

int main()
{
    // function declaration
    void createNode(struct Node *, int);
    void insertNode(struct Node * head, int data);
    void display(struct Node * head);
    void delete(struct Node * *head);

    struct Node *head = (struct Node *)malloc(sizeof(struct Node));

    createNode(head, 20);
    insertNode(head, 30);
    insertNode(head, 40);
    delete(&head);

    display(head);
}

void createNode(struct Node *head, int data)
{
    head->data = data;
    head->next = NULL;
}

void insertNode(struct Node *head, int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    createNode(newNode, data);

    while (head->next == NULL)
    {
        head->next = newNode;
        return;
    }

    if (head->next != NULL)
    {
        head = head->next;
    }

    head->next = newNode;
}

void display(struct Node *head)
{
    while (head != NULL)
    {
        printf("Data is %d\n", head->data);
        head = head->next;
    }
}

void delete(struct Node **head)
{
    if (head == NULL)
    {
        return;
    }

    struct Node *temp = *head;
    *head = (*head)->next;

    free(temp);
}