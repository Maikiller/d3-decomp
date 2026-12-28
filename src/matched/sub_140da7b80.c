typedef struct N { int key; struct N *next; } N;
void sub_140da7b80(N **pp, N *node)
{
    N *n = *pp;
    int k = node->key;
    while (n && k >= n->key) {
        pp = &n->next;
        n = n->next;
    }
    node->next = n;
    *pp = node;
}
