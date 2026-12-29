struct Node { struct Node *next; };
extern void (*g_141414840)(struct Node *);

void sub_140c6f130(struct Node **head) {
    while (*head) {
        struct Node *node = *head;
        *head = node->next;
        g_141414840(node);
    }
}
