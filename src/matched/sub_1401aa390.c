typedef struct Node { int tag, id;
void *data;
struct Node *next;
} Node;
void sub_1401a9a00(int);
void sub_1401aa390(Node **head)
{
    if (!head) return;
    Node *node = *head;
    while (node) { int id = node->id;
    node = node->next;
    sub_1401a9a00(id);
    }
}
