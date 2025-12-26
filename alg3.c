#include <stdio.h>
#include <stdlib.h>


struct Node
{
    int data;
    struct Node *next;
};

typedef struct Node Node;


// создание узла
Node* create(int x)
{
    Node *p = (Node*)malloc(sizeof(Node));
    if (p == NULL)
    {
        printf("Ошибка при выделении памяти");
        exit(1);
    }

    p -> data = x;
    p -> next = NULL;
    return p;
}


// добавить новый узел в конец
// phead – адрес первый эл списка
void add(Node **phead, int x)
{
    Node *newnode = create(x);

    if (*phead == NULL)
    {
        *phead = newnode;
        return;
    }

    //дуем по списку до конца
    Node *k = *phead;
    while (k -> next != NULL)
    {
        k = k -> next;
    }

    k -> next = newnode;
}

// вывод содержимого списка
void printed(Node *head)
{
    if (head == NULL)
    {
        printf("Список пуст.\n");
        return;
    }

    Node *k = head;
    while (k!= NULL)
    {
        printf("%d", k -> data);
        if (k -> next != NULL) printf(" -- ");
        k = k -> next;
    }
    printf("\n");
}


//удаление списка
void deletelist(Node **phead)
{
    Node *k = *phead;

    while (k != NULL)
    {
        Node *next = k -> next;
        free(k);
        k = next;
    }

    *phead = NULL;
}

//считаем сколько раз встр x
int count(Node *head, int x)
{
    int cnt = 0;
    Node *k = head;

    while (k != NULL)
    {
        if (k -> data == x) cnt++;
        k = k -> next;
    }

    return cnt;
}

//удалить все x
void deleteX(Node **phead, int x)
{
    //если вначале повторяются X
    while ((*phead != NULL) && ((*phead) -> data == x))
    {
        Node *t = *phead;
        *phead = (*phead) -> next; 
        free(t);
    }

    if (*phead == NULL) return;


    //середина / конец
    Node *k = *phead;

    while (k -> next != NULL)
    {
        if ((k -> next) -> data == x)
        {
            Node *t = k -> next;
            k -> next = (k -> next) -> next;
            free(t);
        }
        else
        {
            k = k -> next;
        }
    }
}


//удалить иксы с частотой больше 1
void finaldelete(Node **phead)
{
    Node *k = *phead;

    while (k != NULL)
    {
        int X = k -> data;
        int cnt = count(*phead, X);

        if (cnt > 1)
        {
            deleteX(phead, X);
            k = *phead;
        }
        else
        {
            k = k -> next;
        }
    }
}




int main(void)
{
    Node *head = NULL;

    printf("Введите колличество элементов:\n");

    int n;
    if (scanf("%d", &n) != 1) 
    {
        printf("Неверный ввод.\n");
        return 1;
    }

    if (n < 0) 
    {
        printf("Количество не может быть отрицательным.\n");
        return 1;
    }

    printf("Введите %d целых чисел через пробел:\n", n);
    for (int i = 0; i < n; i++) {
        int x;

        if (scanf("%d", &x) != 1) {
            printf("Элементы должны быть числами.\n");
            deletelist(&head);
            return 1;
        }

        add(&head, x);
    }

    printf("Исходный список: ");
    printed(head);

    // Удаляем все элементы > 1.
    finaldelete(&head);

    printf("Список после удаления: ");
    printed(head);

    //очищение
    deletelist(&head);

    return 0;
}


