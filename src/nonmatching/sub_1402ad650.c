typedef struct { void *next, *owner; int refs; int x, y, z; } Node;
extern Node *sub_140175460(__int64);

Node *f(void *ctx, const volatile int *src)
{
    Node *node = sub_140175460(0x24);
    node->next = 0;
    node->refs = 1;
    node->x = src[0];
    node->y = src[1];
    node->z = src[2];
    return node;
}
