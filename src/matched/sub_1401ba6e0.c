typedef struct Node { struct Node *prev, *next;
__int64 size;
} Node;
void sub_140175be0(Node *);
void sub_1401ba6e0(Node *head)
{
    Node *cur = head->next;
    head->next = head;
    head->prev = head;
    head->size = 0;
    while (cur != head) { Node *next = cur->next;
    sub_140175be0(cur);
    cur = next;
    }
}
