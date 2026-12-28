typedef struct Node { int tag, id;
void *data;
struct Node *next;
} Node;
void sub_1401a7c10(int);
void sub_1401a8dc0(Node **head)
{
    if (!head) return;
    Node *node = *head;
    while (node) { int id = node->id;
    node = node->next;
    sub_1401a7c10(id);
    }
}
