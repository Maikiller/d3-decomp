typedef struct { __int64 value; } Key;
typedef struct { __int64 data[2]; } Pair;
typedef struct { Key key; Pair pair; } Input;
typedef struct { void *first; __int64 reserved; int count; Key key; Pair pair; } Node;
extern Node *sub_140175460(int);
Node *sub_1405dc460(void *p, Input *src) {
    Node *n = sub_140175460(0x30);
    n->first = 0;
    n->count = 1;
    n->key = src->key;
    n->pair = src->pair;
    return n;
}
