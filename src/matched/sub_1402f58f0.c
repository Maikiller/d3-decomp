typedef struct { char data[0x2d8]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_1402f57a0(Item *, Item *, Item *);
extern void sub_1402f5260(void *, Item *, Tag);

void sub_1402f58f0(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_1402f57a0(dst + 1, a->data + a->size, dst);
    sub_1402f5260(end, a->data + a->size, Tag());
    --a->size;
}
