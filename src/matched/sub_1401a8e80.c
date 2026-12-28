typedef struct Node { int tag, id;
void *data;
struct Node *next;
} Node;
int sub_1401a8b90(int);
int sub_1401a8e80(Node **head)
{
    if (!head) return 0;
    Node *node = *head;
    while (node) { int id = node->id;
    node = node->next;
    if (!sub_1401a8b90(id)) return 0;
    } return 1;
}
