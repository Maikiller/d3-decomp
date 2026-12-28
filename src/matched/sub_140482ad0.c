typedef struct { char data[0x58]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_140482a80(Item *, Item *, Item *);
extern void sub_140482820(void *, Item *, Tag);

void sub_140482ad0(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_140482a80(dst + 1, a->data + a->size, dst);
    sub_140482820(end, a->data + a->size, Tag());
    --a->size;
}
