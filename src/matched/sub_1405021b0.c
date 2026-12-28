typedef struct { char data[0xe8]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_140502090(Item *, Item *, Item *);
extern void sub_140209e10(void *, Item *, Tag);

void sub_1405021b0(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_140502090(dst + 1, a->data + a->size, dst);
    sub_140209e10(end, a->data + a->size, Tag());
    --a->size;
}
