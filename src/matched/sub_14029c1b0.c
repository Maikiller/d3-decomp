typedef struct { __int64 a, b; } Pair;
typedef struct { void *next, *owner; int refs; Pair value; } Node;
extern Node *sub_140175460(__int64);

Node *f(void *unused, const Pair *src)
{
    Node *node = sub_140175460(sizeof(Node));
    node->next = 0;
    node->refs = 1;
    node->value = *src;
    return node;
}
