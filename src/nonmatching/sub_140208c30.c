typedef struct { void *key, *value; } Pair;
typedef struct { void *key, *value, *extra; } Entry;
extern int sub_140175c80(void *, void *, int, void *, Pair);

unsigned char sub_140208c30(Entry *a, Pair *b)
{
    return sub_140175c80(a->key, a->value, 0, a->extra, *b) == 0;
}
