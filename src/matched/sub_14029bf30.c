typedef struct { void *first; char rest[0x200]; } Input;
typedef struct { void *next, *owner; int refs, reserved; char value[0x208]; } Node;
extern Node *sub_140175460(__int64);
extern void sub_1401ba4e0(void *, void *, void *);

Node *f(void *unused, Input *src)
{
    Node *node = sub_140175460(0x220);
    node->next = 0;
    node->refs = 1;
    sub_1401ba4e0(node->value, src->first, src->rest);
    return node;
}
