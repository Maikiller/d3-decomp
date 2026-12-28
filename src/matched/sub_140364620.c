struct Node {
    char fields[0x178];
    struct Node *next;
};
void sub_140364520(struct Node *);
void sub_140364620(char *p)
{
    struct Node *node = *(struct Node **)(p + 0x10);
    while (node) {
        struct Node *current = node;
        node = current->next;
        sub_140364520(current);
    }
}
