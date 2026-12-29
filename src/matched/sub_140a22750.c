typedef struct Node { void *data; struct Node *next; } Node;
extern Node *sub_140a40a20(void *, int);
Node *sub_140a22750(void *pool, Node **head, void *value)
{
    Node *n = sub_140a40a20(pool,0x10);
    if (n) {
        n->next = *head;
        n->data = value;
        *head = n;
    }
    return n;
}
